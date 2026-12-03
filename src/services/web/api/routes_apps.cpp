#include "routes.h"
#include "http.h"

#include "keira/catalog/catalog_client.h"
#include "keira/wallpaper_files.h"

static const char* typeName(ExecutionType type) {
    switch (type) {
        case EXEC_TYPE_LUA:
            return "lua";
        case EXEC_TYPE_BINARY:
            return "binary";
        case EXEC_TYPE_ARCHIVE:
            return "archive";
        case EXEC_TYPE_IMAGE:
            return "image";
        default:
            return "unknown";
    }
}

// Splits "<kind>/<id>[/<action>]" from the URL. id may hold any character but "/"
static bool parseAppPath(httpd_req_t* req, CatalogCategory& cat, String& id, String& action) {
    String rest = webPathAfter(req, WEB_API_PREFIX "/apps/");
    int slash = rest.indexOf('/');
    if (slash <= 0 || !CatalogClient::parseCategory(rest.substring(0, slash), cat)) return false;
    rest = rest.substring(slash + 1);
    slash = rest.indexOf('/');
    id = slash < 0 ? rest : rest.substring(0, slash);
    action = slash < 0 ? "" : rest.substring(slash + 1);
    return CatalogClient::isSafeName(id);
}

// GET /api/v1/apps: installed apps and wallpapers
static esp_err_t listHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument doc;
    JsonArray apps = doc["apps"].to<JsonArray>();
    for (CatalogCategory cat : {CATALOG_CATEGORY_APPS, CATALOG_CATEGORY_WALLPAPERS}) {
        for (const catalog_entry& entry : CatalogClient::listInstalled(cat)) {
            JsonObject obj = apps.add<JsonObject>();
            obj["kind"] = CatalogClient::categoryName(cat);
            obj["id"] = entry.id;
            obj["name"] = entry.name;
            obj["short_description"] = entry.short_description;
            obj["author"] = entry.author;
            obj["type"] = typeName(CatalogClient::effectiveType(entry));
            obj["path"] = CatalogClient::entryFilePath(entry);
            obj["installed"] = CatalogClient::isInstalled(entry);
            String version = CatalogClient::installedVersion(cat, entry.id);
            if (version.length()) obj["version"] = version;
            else obj["version"] = nullptr;
            obj["installed_at"] = CatalogClient::installedAt(cat, entry.id);
        }
    }
    String wallpaper = currentWallpaper();
    if (wallpaper.length()) doc["wallpaper"] = wallpaper;
    else doc["wallpaper"] = nullptr;
    return webSendJson(req, 200, doc);
}

// POST /api/v1/apps/install {kind, id}: Lilka downloads it from the catalog itself
static esp_err_t installHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument body;
    if (!webReadJson(req, body)) return ESP_OK;
    CatalogCategory cat;
    String kind = body["kind"] | "";
    String id = body["id"] | "";
    if (!CatalogClient::parseCategory(kind, cat))
        return webSendError(req, 400, "bad_kind", "kind is apps or wallpapers");
    if (!CatalogClient::isSafeName(id)) return webSendError(req, 400, "bad_id");

    uint32_t jobId = web.submitJob(WEB_JOB_INSTALL, kind, id);
    if (jobId == 0) return webSendError(req, 503, "busy", "Too many jobs, try again later");
    JsonDocument doc;
    doc["job"] = jobId;
    return webSendJson(req, 202, doc);
}

void runInstallJob(WebService& web, const WebJob& job) {
    CatalogCategory cat;
    if (!CatalogClient::parseCategory(job.arg, cat)) {
        web.updateJob(job.id, WEB_JOB_FAILED, -1, "bad kind");
        return;
    }

    // Progress of the current file, good enough for a progress bar
    int lastProgress = -1;
    catalog_entry entry;
    String detail;
    CatalogError err = CatalogClient::install(
        cat,
        job.arg2,
        entry,
        [&web, &job, &lastProgress](const String& file, size_t done, size_t total) {
            int progress = total > 0 ? done * 100 / total : -1;
            if (progress != lastProgress) {
                lastProgress = progress;
                web.updateJob(job.id, WEB_JOB_RUNNING, progress, file);
            }
        },
        detail
    );

    switch (err) {
        case CATALOG_OK:
            web.updateJob(job.id, WEB_JOB_DONE, 100, CatalogClient::entryFilePath(entry));
            break;
        case CATALOG_ERR_NETWORK:
            web.updateJob(job.id, WEB_JOB_FAILED, -1, "network error " + detail);
            break;
        case CATALOG_ERR_IO:
            web.updateJob(job.id, WEB_JOB_FAILED, -1, "can't write to SD card: " + detail);
            break;
        case CATALOG_ERR_NO_ENTRY:
            web.updateJob(job.id, WEB_JOB_FAILED, -1, "nothing to install");
            break;
        default:
            web.updateJob(job.id, WEB_JOB_FAILED, -1, "bad manifest");
            break;
    }
}

// POST /api/v1/apps/<kind>/<id>/run
static esp_err_t appActionHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    CatalogCategory cat;
    String id, action;
    if (!parseAppPath(req, cat, id, action)) return webSendError(req, 400, "bad_path");
    if (action != "run") return webSendError(req, 404, "not_found");

    catalog_entry entry;
    if (!CatalogClient::readInstalled(cat, id, entry) || !CatalogClient::isInstalled(entry)) {
        return webSendError(req, 404, "not_installed");
    }
    return webLaunchPath(web, req, CatalogClient::entryFilePath(entry), false);
}

// DELETE /api/v1/apps/<kind>/<id>
static esp_err_t removeHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    CatalogCategory cat;
    String id, action;
    if (!parseAppPath(req, cat, id, action) || action.length()) return webSendError(req, 400, "bad_path");
    if (CatalogClient::remove(cat, id) != CATALOG_OK) return webSendError(req, 404, "not_installed");
    return webSendOk(req);
}

// POST /api/v1/wallpaper {path} or {kind, id}
static esp_err_t wallpaperHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument body;
    if (!webReadJson(req, body)) return ESP_OK;

    // A Lua wallpaper is a special script (draw callbacks, no buttons). An app like 2048 isn't one,
    // so only catalog wallpapers and plain images qualify
    String path;
    if (body["path"].is<const char*>()) {
        if (!webCanonicalPath(body["path"].as<String>(), path)) return webSendError(req, 400, "bad_path");
        String lower = path;
        lower.toLowerCase();
        String wallpapers = CatalogClient::categoryDir(CATALOG_CATEGORY_WALLPAPERS) + "/";
        if (lower.endsWith(".lua") && !path.startsWith(wallpapers)) {
            return webSendError(req, 400, "not_wallpaper", "Only catalog wallpapers and images can be wallpapers");
        }
    } else {
        CatalogCategory cat;
        catalog_entry entry;
        if (!CatalogClient::parseCategory(body["kind"] | "", cat) ||
            !CatalogClient::readInstalled(cat, body["id"] | "", entry)) {
            return webSendError(req, 404, "not_installed");
        }
        if (cat != CATALOG_CATEGORY_WALLPAPERS) {
            return webSendError(req, 400, "not_wallpaper", "Apps can't be wallpapers");
        }
        path = CatalogClient::entryFilePath(entry);
    }

    String err;
    if (!setWallpaper(path, err)) {
        int status = err == "not_found" ? 404 : err == "unsupported" ? 400 : 500;
        return webSendError(req, status, err.c_str(), "Wallpaper must be a .lua script or an image");
    }
    JsonDocument doc;
    doc["ok"] = true;
    doc["wallpaper"] = currentWallpaper();
    return webSendJson(req, 200, doc);
}

// DELETE /api/v1/wallpaper
static esp_err_t clearWallpaperHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    if (!clearWallpaper()) return webSendError(req, 500, "io_error");
    return webSendOk(req);
}

void registerAppRoutes(WebService& web) {
    web.addRoute(WEB_API_PREFIX "/apps", HTTP_GET, listHandler);
    // Exact route first: the wildcard below would take it otherwise
    web.addRoute(WEB_API_PREFIX "/apps/install", HTTP_POST, installHandler);
    web.addRoute(WEB_API_PREFIX "/apps/*", HTTP_POST, appActionHandler);
    web.addRoute(WEB_API_PREFIX "/apps/*", HTTP_DELETE, removeHandler);
    web.addRoute(WEB_API_PREFIX "/wallpaper", HTTP_POST, wallpaperHandler);
    web.addRoute(WEB_API_PREFIX "/wallpaper", HTTP_DELETE, clearWallpaperHandler);
}
