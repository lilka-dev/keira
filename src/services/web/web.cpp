#include "web.h"

#include <Preferences.h>

#include "keira/ksystem.h"
#include "keira/mutex.h"
#include "services/mdns/mdns.h"
#include "services/web/api/http.h"
#include "services/web/api/routes.h"

#define WEB_NVS_DEVMODE_KEY "devmode"
#define WEB_TOKEN_FLUSH_MS  300000
// TLS runs in the worker. Its stack and mbedtls buffers both come from internal RAM, which WiFi needs too,
// so the worker only exists while there are jobs
#define WEB_JOB_WORKER_STACK 12288

WebService::WebService() : Service("web"), pairing(tokens) {
    setktStackSize(8192);
    for (auto& slot : authFails) {
        slot.fails = 0;
        slot.windowStart = 0;
        slot.blockedUntil = 0;
    }

    NVS_LOCK;
    Preferences prefs;
    prefs.begin(getName(), true);
    devMode = prefs.getBool(WEB_NVS_DEVMODE_KEY, false);
    prefs.end();
    NVS_UNLOCK;
}

WebService::~WebService() {
    vSemaphoreDelete(jobMtx);
}

TokenStore& WebService::getTokens() {
    return tokens;
}

PairingManager& WebService::getPairing() {
    return pairing;
}

bool WebService::getDevMode() {
    return devMode;
}

void WebService::setDevMode(bool enabled) {
    devMode = enabled;
    NVS_LOCK;
    Preferences prefs;
    prefs.begin(getName(), false);
    prefs.putBool(WEB_NVS_DEVMODE_KEY, enabled);
    prefs.end();
    NVS_UNLOCK;
}

String WebService::getIp() {
    return networkService ? networkService->getipAddr() : "";
}

String WebService::getHostname() {
    MDNSService* mdns = static_cast<MDNSService*>(ksystem.services["mdns"]);
    return mdns ? mdns->getHostname() : MDNS_DEFAULT_HOSTNAME;
}

void WebService::requestRestart() {
    pendingRestart = true;
}

bool WebService::getSdUsage(uint64_t& total, uint64_t& used) {
    KMTX_LOCK(jobMtx);
    bool busy = workerRunning;
    KMTX_UNLOCK(jobMtx);

    bool stale = !sdUsageKnown || millis() - sdUsageAt > WEB_SD_USAGE_TTL_MS;
    if (stale && !busy && lilka::fileutils.isSDAvailable()) {
        sdTotal = SD.totalBytes();
        sdUsed = SD.usedBytes();
        sdUsageAt = millis();
        sdUsageKnown = true;
    }
    total = sdTotal;
    used = sdUsed;
    return sdUsageKnown;
}

//============================================================================
// Routing and guard
//============================================================================

void WebService::addRoute(const char* uri, httpd_method_t method, WebHandler handler, uint8_t flags) {
    if (routeCount >= WEB_MAX_ROUTES) {
        lilka::serial.err("Web: too many routes, %s skipped", uri);
        return;
    }
    Route& route = routes[routeCount++];
    route.web = this;
    route.handler = handler;
    route.flags = flags;
    route.method = method;
    strncpy(route.uri, uri, sizeof(route.uri) - 1);
    route.uri[sizeof(route.uri) - 1] = 0;
}

bool WebService::checkHost(httpd_req_t* req) {
    String host = webHeader(req, "Host");
    int colon = host.lastIndexOf(':');
    // Keep IPv6 literals ("[::1]") intact
    if (colon > 0 && host.indexOf(']') < colon) host = host.substring(0, colon);
    host.toLowerCase();
    if (host.length() == 0) return false;

    String hostname = getHostname();
    hostname.toLowerCase();
    String ip = getIp();
    return host == ip || host == hostname || host == hostname + ".local" || host == "localhost" || host == "127.0.0.1";
}

bool WebService::checkOrigin(httpd_req_t* req) {
    if (req->method == HTTP_GET || req->method == HTTP_HEAD) return true;
    String origin = webHeader(req, "Origin");
    // Tools like curl send no Origin. Browsers always send it on POST/PUT/DELETE
    if (origin.length() == 0) return true;
    origin.toLowerCase();
    String host = webHeader(req, "Host");
    host.toLowerCase();
    return origin == "http://" + host;
}

bool WebService::isBlocked(const String& ip) {
    uint32_t t = millis();
    for (const auto& slot : authFails) {
        if (slot.ip == ip && slot.blockedUntil && static_cast<int32_t>(slot.blockedUntil - t) > 0) return true;
    }
    return false;
}

void WebService::noteAuthFailure(const String& ip) {
    uint32_t t = millis();
    AuthFail* slot = NULL;
    AuthFail* oldest = &authFails[0];
    for (auto& s : authFails) {
        if (s.ip == ip) slot = &s;
        if (s.windowStart < oldest->windowStart) oldest = &s;
    }
    if (!slot) {
        slot = oldest;
        slot->ip = ip;
        slot->fails = 0;
        slot->windowStart = t;
        slot->blockedUntil = 0;
    }
    if (t - slot->windowStart > 60000) {
        slot->fails = 0;
        slot->windowStart = t;
    }
    if (++slot->fails >= WEB_AUTH_FAIL_MAX) {
        slot->blockedUntil = t + WEB_AUTH_BLOCK_MS;
        slot->fails = 0;
        slot->windowStart = t;
        lilka::serial.log("Web: %s blocked for too many bad tokens", ip.c_str());
    }
}

esp_err_t WebService::dispatch(httpd_req_t* req) {
    Route* route = static_cast<Route*>(req->user_ctx);
    WebService& web = *route->web;

    if (!web.checkHost(req)) {
        return webSendError(req, 421, "bad_host", "Use this device's address or name");
    }
    if (!web.checkOrigin(req)) {
        return webSendError(req, 403, "bad_origin", "Requests from other sites go through /bridge");
    }

    WebCaller caller;
    caller.ip = webClientIp(req);

    if (!(route->flags & WEB_ROUTE_PUBLIC)) {
        if (web.isBlocked(caller.ip)) {
            return webSendError(req, 429, "too_many_attempts", "Too many bad tokens, try again in a minute");
        }
        String auth = webHeader(req, "Authorization");
        String token = auth.startsWith("Bearer ") ? auth.substring(7) : "";
        token.trim();
        caller.clientId = web.tokens.verify(token);
        if (caller.clientId.length() == 0) {
            web.noteAuthFailure(caller.ip);
            return webSendError(req, 401, "unauthorized", "Pair this browser first");
        }
    }

    return route->handler(web, req, caller);
}

void WebService::startServer() {
    if (server) return;

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.server_port = 80;
    config.max_uri_handlers = WEB_MAX_ROUTES;
    config.uri_match_fn = httpd_uri_match_wildcard;
    config.lru_purge_enable = true;
    config.stack_size = 8192;
    config.recv_wait_timeout = 10;
    config.send_wait_timeout = 10;

    if (routeCount == 0) {
        registerWebRoutes(*this);
    }

    lilka::serial.log("Web: starting API on port %d", config.server_port);
    if (httpd_start(&server, &config) != ESP_OK) {
        lilka::serial.err("Web: failed to start server");
        server = NULL;
        return;
    }
    for (size_t i = 0; i < routeCount; i++) {
        httpd_uri_t uri = {
            .uri = routes[i].uri,
            .method = routes[i].method,
            .handler = dispatch,
            .user_ctx = &routes[i],
        };
        if (httpd_register_uri_handler(server, &uri) != ESP_OK) {
            lilka::serial.err("Web: failed to register %s", routes[i].uri);
        }
    }
}

void WebService::stopServer() {
    if (!server) return;
    lilka::serial.log("Web: stopping");
    httpd_stop(server);
    server = NULL;
}

//============================================================================
// Jobs
//============================================================================

uint32_t WebService::submitJob(WebJobType type, const String& arg, const String& arg2, uint32_t launchId) {
    KMTX_LOCK(jobMtx);
    // Drop the oldest finished jobs to make room
    while (jobs.size() >= WEB_MAX_JOBS) {
        auto finished = jobs.end();
        for (auto it = jobs.begin(); it != jobs.end(); ++it) {
            if (it->state == WEB_JOB_DONE || it->state == WEB_JOB_FAILED) {
                finished = it;
                break;
            }
        }
        if (finished == jobs.end()) {
            KMTX_UNLOCK(jobMtx);
            return 0;
        }
        jobs.erase(finished);
    }
    WebJob job;
    // Id 0 means "no job", skip it on overflow
    lastJobId = lastJobId == UINT32_MAX ? 1 : lastJobId + 1;
    job.id = lastJobId;
    job.type = type;
    job.state = WEB_JOB_QUEUED;
    job.progress = -1;
    job.arg = arg;
    job.arg2 = arg2;
    job.launchId = launchId;
    jobs.push_back(job);
    bool queued = xQueueSend(jobQueue, &job.id, 0) == pdTRUE;
    // Same lock as the worker's exit check, so a job can't slip in while the worker is leaving
    if (queued && !workerRunning) {
        workerRunning = xTaskCreate(jobWorker, "webjobs", WEB_JOB_WORKER_STACK, this, 1, NULL) == pdPASS;
    }
    bool started = workerRunning;
    KMTX_UNLOCK(jobMtx);

    if (!queued) updateJob(job.id, WEB_JOB_FAILED, -1, "Job queue is full");
    else if (!started) updateJob(job.id, WEB_JOB_FAILED, -1, "Not enough memory to start the job");
    return job.id;
}

bool WebService::getJob(uint32_t id, WebJob& out) {
    KMTX_LOCK(jobMtx);
    bool found = false;
    for (const WebJob& job : jobs) {
        if (job.id == id) {
            out = job;
            found = true;
            break;
        }
    }
    KMTX_UNLOCK(jobMtx);
    return found;
}

void WebService::updateJob(uint32_t id, WebJobState state, int progress, const String& message) {
    KMTX_LOCK(jobMtx);
    for (WebJob& job : jobs) {
        if (job.id == id) {
            job.state = state;
            job.progress = progress;
            if (message.length() || state == WEB_JOB_DONE || state == WEB_JOB_FAILED) job.message = message;
            break;
        }
    }
    KMTX_UNLOCK(jobMtx);
}

void WebService::jobWorker(void* arg) {
    WebService* web = static_cast<WebService*>(arg);
    uint32_t id;
    while (true) {
        if (xQueueReceive(web->jobQueue, &id, 0) != pdTRUE) {
            // Leave when there's nothing left, frees the stack for WiFi and TLS
            KMTX_LOCK(web->jobMtx);
            if (uxQueueMessagesWaiting(web->jobQueue) == 0) {
                web->workerRunning = false;
                KMTX_UNLOCK(web->jobMtx);
                lilka::serial.log(
                    "Web: jobs done, worker stack left %u bytes",
                    uxTaskGetStackHighWaterMark(NULL) * sizeof(StackType_t)
                );
                vTaskDelete(NULL);
                return;
            }
            KMTX_UNLOCK(web->jobMtx);
            continue;
        }
        WebJob job;
        if (!web->getJob(id, job)) continue;
        web->updateJob(id, WEB_JOB_RUNNING, -1);
        web->runJob(job);
    }
}

void WebService::runJob(const WebJob& job) {
    switch (job.type) {
        case WEB_JOB_RUN: {
            // Wait for the top app to take the launch on its next frame
            uint32_t started = millis();
            while (ksystem.apps.isLaunchPending(job.launchId) && millis() - started < WEB_LAUNCH_WAIT_MS) {
                vTaskDelay(pdMS_TO_TICKS(50));
            }
            if (ksystem.apps.cancelLaunch(job.launchId)) {
                updateJob(
                    job.id, WEB_JOB_FAILED, -1, "busy: the app on screen didn't let go, try from the home screen"
                );
            } else {
                updateJob(job.id, WEB_JOB_DONE, 100, "started");
            }
            break;
        }
        case WEB_JOB_INSTALL:
            runInstallJob(*this, job);
            break;
    }
}

//============================================================================
// Service loop
//============================================================================

void WebService::run() {
    tokens.load();

    jobQueue = xQueueCreate(WEB_MAX_JOBS, sizeof(uint32_t));

    while (networkService == NULL) {
        networkService = static_cast<NetworkService*>(ksystem.services["network"]);
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }

    bool wasOnline = false;
    uint32_t lastFlush = millis();

    while (true) {
        if (pendingRestart) {
            tokens.flush();
            vTaskDelay(pdMS_TO_TICKS(1500));
            esp_restart();
        }

        bool isOnline = networkService->getnetworkState() == NetworkState::NETWORK_STATE_ONLINE;
        if (getEnabled() && isOnline && !wasOnline) {
            startServer();
            wasOnline = true;
        } else if ((!getEnabled() || !isOnline) && wasOnline) {
            wasOnline = false;
            stopServer();
        }

        if (millis() - lastFlush > WEB_TOKEN_FLUSH_MS) {
            tokens.flush();
            lastFlush = millis();
        }

        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}
