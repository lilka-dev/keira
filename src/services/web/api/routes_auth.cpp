#include "routes.h"
#include "http.h"

#include "keira/ksystem.h"
#include "keira/keira_lang.h"

// Sites allowed to drive the bridge page. Developer mode adds local test pages
static const char* const BRIDGE_ORIGINS[] = {"https://catalog.lilka.dev"};
static const char* const BRIDGE_DEV_ORIGINS[] =
    {"http://localhost:8000", "http://localhost:5173", "http://127.0.0.1:8000", "http://127.0.0.1:5173"};

// GET /api/v1/info, public: just enough to show which device this is
static esp_err_t infoHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument doc;
    doc["name"] = web.getHostname();
    doc["model"] = ARDUINO_BOARD;
    doc["keira"] = ksystem.getVersionStr();
    doc["api"] = WEB_API_VERSION;
    doc["dev_mode"] = web.getDevMode();
    JsonArray origins = doc["bridge_origins"].to<JsonArray>();
    for (const char* origin : BRIDGE_ORIGINS)
        origins.add(origin);
    if (web.getDevMode()) {
        for (const char* origin : BRIDGE_DEV_ORIGINS)
            origins.add(origin);
    }
    return webSendJson(req, 200, doc);
}

// POST /api/v1/pair {client}, public
static esp_err_t pairHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument body;
    if (!webReadJson(req, body)) return ESP_OK;

    PairTicket ticket;
    String err;
    if (!web.getPairing().create(body["client"] | "", caller.ip, ticket, err)) {
        int status = err == "too_many_requests" || err == "pairing_locked" ? 429 : 409;
        String message;
        if (err == "pairing_locked") message = "Too many wrong combos, try again in a minute";
        else if (err == "pairing_busy") message = "This computer already waits for pairing";
        else if (err == "clients_full") message = "Too many paired browsers, remove one in Settings on Lilka";
        else message = "Too many pairing requests at once";
        return webSendError(req, status, err.c_str(), message);
    }

    // Web access shows requests itself; elsewhere a short toast says one is waiting
    if (ksystem.apps.getTopAppName() != K_S_WEB_ACCESS) ksystem.apps.startToast(K_S_WEB_PAIR_TOAST, 5000);

    JsonDocument doc;
    doc["request"] = ticket.id;
    doc["secret"] = ticket.secret;
    JsonArray combo = doc["combo"].to<JsonArray>();
    for (int i = 0; i < PAIR_COMBO_LEN; i++)
        combo.add(PairingManager::buttonName(ticket.combo[i]));
    doc["expires_in"] = ticket.expiresInMs / 1000;
    return webSendJson(req, 200, doc);
}

// GET /api/v1/pair/<request> with X-Pair-Secret, public
static esp_err_t pairStatusHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    String id = webPathAfter(req, WEB_API_PREFIX "/pair/");
    String secret = webHeader(req, "X-Pair-Secret");
    String token, clientId;
    PairStatus status = web.getPairing().poll(id, secret, token, clientId);

    JsonDocument doc;
    switch (status) {
        case PAIR_PENDING:
            doc["status"] = "pending";
            break;
        case PAIR_APPROVED:
            doc["status"] = "approved";
            doc["token"] = token;
            doc["client_id"] = clientId;
            break;
        case PAIR_DENIED:
            doc["status"] = "denied";
            break;
        default:
            doc["status"] = "expired";
            break;
    }
    return webSendJson(req, 200, doc);
}

static void clientToJson(JsonObject obj, const WebClientInfo& c) {
    obj["id"] = c.id;
    obj["name"] = c.name;
    obj["created"] = c.created;
    obj["last_seen"] = c.lastSeen;
}

// GET /api/v1/auth/me
static esp_err_t meHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    for (const WebClientInfo& c : web.getTokens().list()) {
        if (c.id == caller.clientId) {
            JsonDocument doc;
            clientToJson(doc.to<JsonObject>(), c);
            return webSendJson(req, 200, doc);
        }
    }
    return webSendError(req, 401, "unauthorized");
}

// DELETE /api/v1/auth/me: unpair this browser
static esp_err_t forgetMeHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    web.getTokens().remove(caller.clientId);
    return webSendOk(req);
}

// GET /api/v1/auth/clients
static esp_err_t clientsHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    JsonDocument doc;
    JsonArray list = doc["clients"].to<JsonArray>();
    for (const WebClientInfo& c : web.getTokens().list()) {
        JsonObject obj = list.add<JsonObject>();
        clientToJson(obj, c);
        obj["current"] = c.id == caller.clientId;
    }
    return webSendJson(req, 200, doc);
}

// DELETE /api/v1/auth/clients/<id>
static esp_err_t removeClientHandler(WebService& web, httpd_req_t* req, const WebCaller& caller) {
    String id = webPathAfter(req, WEB_API_PREFIX "/auth/clients/");
    if (!web.getTokens().remove(id)) return webSendError(req, 404, "not_found", "No such client");
    return webSendOk(req);
}

void registerAuthRoutes(WebService& web) {
    web.addRoute(WEB_API_PREFIX "/info", HTTP_GET, infoHandler, WEB_ROUTE_PUBLIC);
    web.addRoute(WEB_API_PREFIX "/pair", HTTP_POST, pairHandler, WEB_ROUTE_PUBLIC);
    web.addRoute(WEB_API_PREFIX "/pair/*", HTTP_GET, pairStatusHandler, WEB_ROUTE_PUBLIC);
    web.addRoute(WEB_API_PREFIX "/auth/me", HTTP_GET, meHandler);
    web.addRoute(WEB_API_PREFIX "/auth/me", HTTP_DELETE, forgetMeHandler);
    web.addRoute(WEB_API_PREFIX "/auth/clients", HTTP_GET, clientsHandler);
    web.addRoute(WEB_API_PREFIX "/auth/clients/*", HTTP_DELETE, removeClientHandler);
}
