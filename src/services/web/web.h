#pragma once

#include <atomic>
#include <vector>
#include <esp_http_server.h>
#include <freertos/queue.h>

#include "keira/service.h"
#include "services/network/network.h"
#include "services/web/auth/tokenstore.h"
#include "services/web/auth/pairing.h"

// Web API v1. See docs/webapi.md for the protocol.
//
// Every request passes the guard first:
// - Host must name this device (blocks DNS rebinding)
// - a non-GET request with an Origin header must come from this device's own pages (blocks CSRF)
// - API routes need "Authorization: Bearer <token>", which a browser gets by pairing
// Browsers on other sites talk to the API only through the /bridge page, which runs on this origin.

#define WEB_API_PREFIX      "/api/v1"
#define WEB_API_VERSION     1
#define WEB_MAX_ROUTES      48
#define WEB_MAX_JOBS        12
#define WEB_AUTH_FAIL_SLOTS 8
#define WEB_AUTH_FAIL_MAX   10 // bad tokens per minute before an IP is blocked
#define WEB_AUTH_BLOCK_MS   60000
#define WEB_LAUNCH_WAIT_MS  10000
#define WEB_BUFFER_SIZE     4096
#define WEB_SD_USAGE_TTL_MS 30000

// Route needs no token
#define WEB_ROUTE_PUBLIC (1 << 0)

typedef struct {
    String clientId; // empty for public routes
    String ip;
} WebCaller;

class WebService;
typedef esp_err_t (*WebHandler)(WebService& web, httpd_req_t* req, const WebCaller& caller);

typedef enum { WEB_JOB_RUN, WEB_JOB_INSTALL } WebJobType;
typedef enum { WEB_JOB_QUEUED, WEB_JOB_RUNNING, WEB_JOB_DONE, WEB_JOB_FAILED } WebJobState;

typedef struct {
    uint32_t id;
    WebJobType type;
    WebJobState state;
    int progress; // 0..100, -1 if unknown
    String message;
    // Arguments
    String arg;
    String arg2;
    uint32_t launchId;
} WebJob;

class WebService : public Service {
public:
    WebService();
    ~WebService();

    TokenStore& getTokens();
    PairingManager& getPairing();

    // Developer mode lets the bridge accept pages from http://localhost
    bool getDevMode();
    void setDevMode(bool enabled);

    String getIp();
    String getHostname();

    // Routes are registered by api/routes_*.cpp
    void addRoute(const char* uri, httpd_method_t method, WebHandler handler, uint8_t flags = 0);

    // Background jobs. submitJob returns 0 if the queue is full
    uint32_t submitJob(WebJobType type, const String& arg, const String& arg2 = "", uint32_t launchId = 0);
    bool getJob(uint32_t id, WebJob& out);
    void updateJob(uint32_t id, WebJobState state, int progress, const String& message = "");

    // Reboots a moment later, so the current reply still gets out
    void requestRestart();

    // SD card size and usage. Counting used space scans the FAT and holds the card for a long time,
    // which makes a download writing at the same moment fail with EIO. So it's cached, refreshed at most
    // every WEB_SD_USAGE_TTL_MS and never while jobs run. Returns false if it's not known yet
    bool getSdUsage(uint64_t& total, uint64_t& used);

private:
    typedef struct {
        WebService* web;
        WebHandler handler;
        uint8_t flags;
        char uri[64];
        httpd_method_t method;
    } Route;

    typedef struct {
        String ip;
        uint8_t fails;
        uint32_t windowStart;
        uint32_t blockedUntil;
    } AuthFail;

    void run() override;
    void startServer();
    void stopServer();
    static esp_err_t dispatch(httpd_req_t* req);

    bool checkHost(httpd_req_t* req);
    bool checkOrigin(httpd_req_t* req);
    bool isBlocked(const String& ip);
    void noteAuthFailure(const String& ip);

    static void jobWorker(void* arg);
    void runJob(const WebJob& job);

    NetworkService* networkService = NULL;
    httpd_handle_t server = NULL;

    TokenStore tokens;
    PairingManager pairing;
    std::atomic<bool> devMode{false};
    std::atomic<bool> pendingRestart{false};

    // Only used from the httpd task
    uint64_t sdTotal = 0;
    uint64_t sdUsed = 0;
    uint32_t sdUsageAt = 0;
    bool sdUsageKnown = false;

    Route routes[WEB_MAX_ROUTES] = {};
    size_t routeCount = 0;

    AuthFail authFails[WEB_AUTH_FAIL_SLOTS];

    std::vector<WebJob> jobs;
    uint32_t lastJobId = 0;
    QueueHandle_t jobQueue = NULL;
    bool workerRunning = false; // guarded by jobMtx
    SemaphoreHandle_t jobMtx = xSemaphoreCreateMutex();
};
