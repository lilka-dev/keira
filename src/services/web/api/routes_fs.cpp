#include "routes.h"
#include "http.h"

#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <lilka.h>

#include "keira/utils/defer.h"

// Files are served only as types that browsers won't run as a page on this origin
static const char* safeContentType(const String& path) {
    String p = path;
    p.toLowerCase();
    if (p.endsWith(".png")) return "image/png";
    if (p.endsWith(".jpg") || p.endsWith(".jpeg")) return "image/jpeg";
    if (p.endsWith(".gif")) return "image/gif";
    if (p.endsWith(".bmp")) return "image/bmp";
    if (p.endsWith(".mp3")) return "audio/mpeg";
    if (p.endsWith(".wav")) return "audio/wav";
    if (p.endsWith(".lua") || p.endsWith(".txt") || p.endsWith(".json") || p.endsWith(".md") || p.endsWith(".yml") ||
        p.endsWith(".ini") || p.endsWith(".csv") || p.endsWith(".log"))
        return "text/plain; charset=utf-8";
    return "application/octet-stream";
}

static String baseName(const String& path) {
    String name = path.substring(path.lastIndexOf('/') + 1);
    // It goes into a quoted header value
    name.replace("\"", "_");
    return name;
}

// GET /api/v1/fs/list?path=
static esp_err_t listHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    String raw = webQuery(req, "path");
    JsonDocument doc;

    if (raw.length() == 0 || raw == "/") {
        doc["path"] = "/";
        JsonArray entries = doc["entries"].to<JsonArray>();
        if (lilka::fileutils.isSDAvailable()) {
            JsonObject sd = entries.add<JsonObject>();
            sd["name"] = "sd";
            sd["dir"] = true;
        }
        JsonObject spiffs = entries.add<JsonObject>();
        spiffs["name"] = "spiffs";
        spiffs["dir"] = true;
        return webSendJson(req, 200, doc);
    }

    String path;
    if (!webCanonicalPath(raw, path)) return webSendError(req, 400, "bad_path");
    DIR* dir = opendir(path.c_str());
    if (!dir) return webSendError(req, 404, "not_found", "No such folder");
    Defer closeDir([dir]() { closedir(dir); });

    doc["path"] = path;
    JsonArray entries = doc["entries"].to<JsonArray>();
    const struct dirent* ent;
    while ((ent = readdir(dir)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        String full = path + "/" + ent->d_name;
        struct stat st;
        JsonObject e = entries.add<JsonObject>();
        // String makes ArduinoJson copy it: readdir() reuses d_name for the next entry
        e["name"] = String(ent->d_name);
        if (stat(full.c_str(), &st) == 0) {
            e["dir"] = S_ISDIR(st.st_mode);
            if (!S_ISDIR(st.st_mode)) e["size"] = static_cast<uint64_t>(st.st_size);
            if (st.st_mtime > 0) e["mtime"] = static_cast<uint32_t>(st.st_mtime);
        } else {
            e["dir"] = ent->d_type == DT_DIR;
        }
    }
    return webSendJson(req, 200, doc);
}

// GET /api/v1/fs/file?path=[&download=1], supports Range
static esp_err_t readHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    String path;
    if (!webCanonicalPath(webQuery(req, "path"), path)) return webSendError(req, 400, "bad_path");
    struct stat st;
    if (stat(path.c_str(), &st) != 0 || S_ISDIR(st.st_mode)) return webSendError(req, 404, "not_found");

    size_t size = st.st_size;
    size_t start = 0;
    size_t end = size ? size - 1 : 0;
    bool partial = false;

    String range = webHeader(req, "Range");
    if (range.startsWith("bytes=") && size > 0) {
        String spec = range.substring(6);
        int dash = spec.indexOf('-');
        if (dash < 0 || spec.indexOf(',') >= 0) return webSendError(req, 416, "bad_range");
        String from = spec.substring(0, dash);
        String to = spec.substring(dash + 1);
        if (from.length() == 0) {
            // Last N bytes
            size_t n = to.toInt();
            if (n == 0) return webSendError(req, 416, "bad_range");
            start = n >= size ? 0 : size - n;
        } else {
            start = from.toInt();
            if (to.length()) end = to.toInt();
        }
        if (start >= size || end < start) return webSendError(req, 416, "bad_range");
        if (end >= size) end = size - 1;
        partial = true;
    }

    FILE* file = fopen(path.c_str(), "rb");
    if (!file) return webSendError(req, 500, "io_error", "Can't open file");
    Defer closeFile([file]() { fclose(file); });
    if (start && fseek(file, start, SEEK_SET) != 0) return webSendError(req, 500, "io_error");

    httpd_resp_set_type(req, safeContentType(path));
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    httpd_resp_set_hdr(req, "X-Content-Type-Options", "nosniff");
    httpd_resp_set_hdr(req, "Content-Security-Policy", "sandbox; default-src 'none'");
    httpd_resp_set_hdr(req, "Accept-Ranges", "bytes");
    String disposition;
    if (webQuery(req, "download") == "1") {
        disposition = "attachment; filename=\"" + baseName(path) + "\"";
        httpd_resp_set_hdr(req, "Content-Disposition", disposition.c_str());
    }
    String contentRange;
    if (partial) {
        httpd_resp_set_status(req, webStatusText(206));
        contentRange = "bytes " + String(start) + "-" + String(end) + "/" + String(size);
        httpd_resp_set_hdr(req, "Content-Range", contentRange.c_str());
    }

    char* buf = static_cast<char*>(malloc(WEB_BUFFER_SIZE));
    if (!buf) return webSendError(req, 500, "no_memory");
    size_t remaining = size ? end - start + 1 : 0;
    esp_err_t err = ESP_OK;
    while (remaining > 0) {
        size_t n = fread(buf, 1, remaining < WEB_BUFFER_SIZE ? remaining : WEB_BUFFER_SIZE, file);
        if (n == 0) break;
        err = httpd_resp_send_chunk(req, buf, n);
        if (err != ESP_OK) break;
        remaining -= n;
    }
    free(buf);
    if (err == ESP_OK) err = httpd_resp_send_chunk(req, NULL, 0);
    return err;
}

// PUT /api/v1/fs/file?path=[&overwrite=1], raw file as the body
static esp_err_t writeHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    String path;
    if (!webCanonicalPath(webQuery(req, "path"), path) || webIsRootPath(path)) {
        return webSendError(req, 400, "bad_path");
    }
    struct stat st;
    bool exists = stat(path.c_str(), &st) == 0;
    if (exists && S_ISDIR(st.st_mode)) return webSendError(req, 409, "is_dir", "A folder has this name");
    if (exists && webQuery(req, "overwrite") != "1") return webSendError(req, 409, "exists", "File already exists");

    String parent = path.substring(0, path.lastIndexOf('/'));
    // Mount points ("/sd") don't stat(), but they're folders
    if (!webIsRootPath(parent) && (stat(parent.c_str(), &st) != 0 || !S_ISDIR(st.st_mode))) {
        return webSendError(req, 404, "not_found", "Folder doesn't exist");
    }

    // Write next to the target first, so a broken upload never replaces a good file
    String tmp = path + ".part";
    FILE* file = fopen(tmp.c_str(), "wb");
    if (!file) return webSendError(req, 500, "io_error", "Can't create file");

    char* buf = static_cast<char*>(malloc(WEB_BUFFER_SIZE));
    if (!buf) {
        fclose(file);
        unlink(tmp.c_str());
        return webSendError(req, 500, "no_memory");
    }
    size_t remaining = req->content_len;
    String error;
    while (remaining > 0) {
        int n = httpd_req_recv(req, buf, remaining < WEB_BUFFER_SIZE ? remaining : WEB_BUFFER_SIZE);
        if (n == HTTPD_SOCK_ERR_TIMEOUT) continue;
        if (n <= 0) {
            error = "Upload was cut off";
            break;
        }
        if (fwrite(buf, 1, n, file) != static_cast<size_t>(n)) {
            error = "Write failed, is the card full?";
            break;
        }
        remaining -= n;
    }
    free(buf);
    if (fclose(file) != 0 && error.length() == 0) error = "Write failed";

    if (error.length()) {
        unlink(tmp.c_str());
        return webSendError(req, 500, "io_error", error);
    }
    if (exists) unlink(path.c_str());
    if (rename(tmp.c_str(), path.c_str()) != 0) {
        unlink(tmp.c_str());
        return webSendError(req, 500, "io_error", "Can't save file");
    }
    JsonDocument doc;
    doc["ok"] = true;
    doc["path"] = path;
    doc["size"] = static_cast<uint32_t>(req->content_len);
    return webSendJson(req, 200, doc);
}

// POST /api/v1/fs/mkdir {path}
static esp_err_t mkdirHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument body;
    if (!webReadJson(req, body)) return ESP_OK;
    String path;
    if (!webCanonicalPath(body["path"] | "", path) || webIsRootPath(path)) return webSendError(req, 400, "bad_path");
    if (mkdir(path.c_str(), 0777) != 0) return webSendError(req, 409, "io_error", "Can't create folder");
    return webSendOk(req);
}

// POST /api/v1/fs/move {from, to}
static esp_err_t moveHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument body;
    if (!webReadJson(req, body)) return ESP_OK;
    String from, to;
    if (!webCanonicalPath(body["from"] | "", from) || !webCanonicalPath(body["to"] | "", to) || webIsRootPath(from) ||
        webIsRootPath(to)) {
        return webSendError(req, 400, "bad_path");
    }
    struct stat st;
    if (stat(to.c_str(), &st) == 0) return webSendError(req, 409, "exists", "Target already exists");
    if (rename(from.c_str(), to.c_str()) != 0) return webSendError(req, 409, "io_error", "Can't move");
    return webSendOk(req);
}

static bool copyFile(const String& from, const String& to) {
    FILE* src = fopen(from.c_str(), "rb");
    if (!src) return false;
    Defer closeSrc([src]() { fclose(src); });
    FILE* dst = fopen(to.c_str(), "wb");
    if (!dst) return false;
    char* buf = static_cast<char*>(malloc(WEB_BUFFER_SIZE));
    bool ok = buf != NULL;
    size_t n;
    while (ok && (n = fread(buf, 1, WEB_BUFFER_SIZE, src)) > 0) {
        ok = fwrite(buf, 1, n, dst) == n;
    }
    free(buf);
    if (fclose(dst) != 0) ok = false;
    if (!ok) unlink(to.c_str());
    return ok;
}

// POST /api/v1/fs/copy {from, to}, files only
static esp_err_t copyHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument body;
    if (!webReadJson(req, body)) return ESP_OK;
    String from, to;
    if (!webCanonicalPath(body["from"] | "", from) || !webCanonicalPath(body["to"] | "", to) || webIsRootPath(to)) {
        return webSendError(req, 400, "bad_path");
    }
    struct stat st;
    if (stat(from.c_str(), &st) != 0) return webSendError(req, 404, "not_found");
    if (S_ISDIR(st.st_mode)) return webSendError(req, 400, "is_dir", "Only files can be copied");
    if (stat(to.c_str(), &st) == 0) return webSendError(req, 409, "exists", "Target already exists");
    if (!copyFile(from, to)) return webSendError(req, 500, "io_error", "Copy failed");
    return webSendOk(req);
}

static bool removeTree(const String& path, int depth) {
    struct stat st;
    if (stat(path.c_str(), &st) != 0) return false;
    if (!S_ISDIR(st.st_mode)) return unlink(path.c_str()) == 0;
    if (depth > 16) return false;
    DIR* dir = opendir(path.c_str());
    if (!dir) return false;
    struct dirent* ent;
    bool ok = true;
    // Collect names first: deleting while iterating confuses some file systems
    std::vector<String> names;
    while ((ent = readdir(dir)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        names.push_back(ent->d_name);
    }
    closedir(dir);
    for (const String& name : names) {
        if (!removeTree(path + "/" + name, depth + 1)) ok = false;
    }
    return ok && rmdir(path.c_str()) == 0;
}

// DELETE /api/v1/fs?path=[&recursive=1]
static esp_err_t deleteHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    String path;
    if (!webCanonicalPath(webQuery(req, "path"), path) || webIsRootPath(path)) {
        return webSendError(req, 400, "bad_path");
    }
    struct stat st;
    if (stat(path.c_str(), &st) != 0) return webSendError(req, 404, "not_found");
    bool ok;
    if (S_ISDIR(st.st_mode)) {
        ok = webQuery(req, "recursive") == "1" ? removeTree(path, 0) : rmdir(path.c_str()) == 0;
        if (!ok && webQuery(req, "recursive") != "1") {
            return webSendError(req, 409, "not_empty", "Folder isn't empty");
        }
    } else {
        ok = unlink(path.c_str()) == 0;
    }
    if (!ok) return webSendError(req, 500, "io_error", "Delete failed");
    return webSendOk(req);
}

void registerFsRoutes(WebService& web) {
    web.addRoute(WEB_API_PREFIX "/fs/list", HTTP_GET, listHandler);
    web.addRoute(WEB_API_PREFIX "/fs/file", HTTP_GET, readHandler);
    web.addRoute(WEB_API_PREFIX "/fs/file", HTTP_PUT, writeHandler);
    web.addRoute(WEB_API_PREFIX "/fs/mkdir", HTTP_POST, mkdirHandler);
    web.addRoute(WEB_API_PREFIX "/fs/move", HTTP_POST, moveHandler);
    web.addRoute(WEB_API_PREFIX "/fs/copy", HTTP_POST, copyHandler);
    web.addRoute(WEB_API_PREFIX "/fs", HTTP_DELETE, deleteHandler);
}
