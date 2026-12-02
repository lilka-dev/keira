#include "routes.h"
#include "http.h"

#include <esp_ota_ops.h>
#include <sys/stat.h>
#include <lilka.h>

#include "keira/ksystem.h"
#include "keira/launch.h"
#include "keira/app.h"

// GET /api/v1/system
static esp_err_t systemHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument doc;
    doc["name"] = web.getHostname();
    doc["ip"] = web.getIp();
    doc["keira"] = ksystem.getVersionStr();
    doc["model"] = ARDUINO_BOARD;
    doc["uptime"] = static_cast<uint32_t>(millis() / 1000);
    doc["heap_free"] = ESP.getFreeHeap();
    doc["psram_free"] = ESP.getFreePsram();
    doc["top_app"] = ksystem.apps.getTopAppName();
    uint64_t total, used;
    if (lilka::fileutils.isSDAvailable() && web.getSdUsage(total, used)) {
        doc["sd"]["total"] = total;
        doc["sd"]["used"] = used;
    } else {
        doc["sd"] = nullptr;
    }
    return webSendJson(req, 200, doc);
}

// POST /api/v1/system/reboot
static esp_err_t rebootHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    web.requestRestart();
    return webSendOk(req);
}

// POST /api/v1/system/firmware, raw firmware image as the body
static esp_err_t firmwareHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    if (req->content_len == 0) return webSendError(req, 400, "bad_request", "Send firmware.bin as the body");

    const esp_partition_t* partition = esp_ota_get_next_update_partition(NULL);
    if (!partition) return webSendError(req, 500, "ota_failed", "No OTA partition");
    if (req->content_len > partition->size) return webSendError(req, 413, "too_large", "Firmware doesn't fit");

    esp_ota_handle_t ota;
    if (esp_ota_begin(partition, req->content_len, &ota) != ESP_OK) {
        return webSendError(req, 500, "ota_failed", "Can't start OTA");
    }

    char* buf = static_cast<char*>(malloc(WEB_BUFFER_SIZE));
    if (!buf) {
        esp_ota_abort(ota);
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
        // The first write checks the image header, so a wrong file fails right away
        if (esp_ota_write(ota, buf, n) != ESP_OK) {
            error = "Not a valid firmware image";
            break;
        }
        remaining -= n;
    }
    free(buf);

    if (error.length() == 0 && esp_ota_end(ota) != ESP_OK) {
        // esp_ota_end frees the handle even on failure
        return webSendError(req, 400, "ota_failed", "Firmware image is damaged");
    } else if (error.length()) {
        esp_ota_abort(ota);
        return webSendError(req, 400, "ota_failed", error);
    }
    if (esp_ota_set_boot_partition(partition) != ESP_OK) {
        return webSendError(req, 500, "ota_failed", "Can't switch boot partition");
    }

    lilka::serial.log("Web: firmware updated, restarting");
    web.requestRestart();
    JsonDocument doc;
    doc["ok"] = true;
    doc["restarting"] = true;
    return webSendJson(req, 200, doc);
}

static esp_err_t jobReply(httpd_req_t* req, WebService& web, uint32_t jobId) {
    if (jobId == 0) return webSendError(req, 503, "busy", "Too many jobs, try again later");
    JsonDocument doc;
    doc["job"] = jobId;
    return webSendJson(req, 202, doc);
}

esp_err_t webLaunchPath(WebService& web, httpd_req_t* req, const String& rawPath, bool binOnly) {
    String path;
    if (!webCanonicalPath(rawPath, path)) return webSendError(req, 400, "bad_path");
    struct stat st;
    if (stat(path.c_str(), &st) != 0 || S_ISDIR(st.st_mode)) return webSendError(req, 404, "not_found");

    String lower = path;
    lower.toLowerCase();
    if (binOnly && !lower.endsWith(".bin"))
        return webSendError(req, 400, "unsupported", "Only .bin files can be booted");

    App* app = createAppForPath(path);
    if (!app) return webSendError(req, 400, "unsupported", "Lilka can't open this file type");

    uint32_t launchId = ksystem.apps.requestLaunch(app);
    if (launchId == 0) return webSendError(req, 409, "busy", "Another launch is in progress");

    uint32_t jobId = web.submitJob(WEB_JOB_RUN, path, "", launchId);
    if (jobId == 0) ksystem.apps.cancelLaunch(launchId);
    return jobReply(req, web, jobId);
}

// POST /api/v1/run {path}
static esp_err_t runHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument body;
    if (!webReadJson(req, body)) return ESP_OK;
    return webLaunchPath(web, req, body["path"] | "", false);
}

// POST /api/v1/system/multiboot {path}
static esp_err_t multibootHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument body;
    if (!webReadJson(req, body)) return ESP_OK;
    return webLaunchPath(web, req, body["path"] | "", true);
}

// GET /api/v1/jobs/<id>
static esp_err_t jobHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    uint32_t id = webPathAfter(req, WEB_API_PREFIX "/jobs/").toInt();
    WebJob job;
    if (id == 0 || !web.getJob(id, job)) return webSendError(req, 404, "not_found", "No such job");

    static const char* const states[] = {"queued", "running", "done", "failed"};
    JsonDocument doc;
    doc["id"] = job.id;
    doc["type"] = job.type == WEB_JOB_RUN ? "run" : "install";
    doc["state"] = states[job.state];
    if (job.progress >= 0) doc["progress"] = job.progress;
    if (job.message.length()) doc["message"] = job.message;
    return webSendJson(req, 200, doc);
}

void registerSystemRoutes(WebService& web) {
    web.addRoute(WEB_API_PREFIX "/system", HTTP_GET, systemHandler);
    web.addRoute(WEB_API_PREFIX "/system/reboot", HTTP_POST, rebootHandler);
    web.addRoute(WEB_API_PREFIX "/system/firmware", HTTP_POST, firmwareHandler);
    web.addRoute(WEB_API_PREFIX "/system/multiboot", HTTP_POST, multibootHandler);
    web.addRoute(WEB_API_PREFIX "/run", HTTP_POST, runHandler);
    web.addRoute(WEB_API_PREFIX "/jobs/*", HTTP_GET, jobHandler);
}
