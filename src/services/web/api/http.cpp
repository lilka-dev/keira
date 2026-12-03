#include "http.h"

#include <lwip/sockets.h>

const char* webStatusText(int status) {
    switch (status) {
        case 200:
            return "200 OK";
        case 202:
            return "202 Accepted";
        case 206:
            return "206 Partial Content";
        case 400:
            return "400 Bad Request";
        case 401:
            return "401 Unauthorized";
        case 403:
            return "403 Forbidden";
        case 404:
            return "404 Not Found";
        case 405:
            return "405 Method Not Allowed";
        case 409:
            return "409 Conflict";
        case 413:
            return "413 Payload Too Large";
        case 416:
            return "416 Range Not Satisfiable";
        case 421:
            return "421 Misdirected Request";
        case 429:
            return "429 Too Many Requests";
        case 503:
            return "503 Service Unavailable";
        default:
            return "500 Internal Server Error";
    }
}

String webHeader(httpd_req_t* req, const char* name) {
    size_t len = httpd_req_get_hdr_value_len(req, name);
    if (len == 0 || len > 512) return "";
    char buf[513];
    if (httpd_req_get_hdr_value_str(req, name, buf, len + 1) != ESP_OK) return "";
    return String(buf);
}

static int hexValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

String webUrlDecode(const String& s) {
    String out;
    out.reserve(s.length());
    for (size_t i = 0; i < s.length(); i++) {
        char c = s[i];
        if (c == '+') {
            out += ' ';
        } else if (c == '%' && i + 2 < s.length() && hexValue(s[i + 1]) >= 0 && hexValue(s[i + 2]) >= 0) {
            out += static_cast<char>(hexValue(s[i + 1]) * 16 + hexValue(s[i + 2]));
            i += 2;
        } else {
            out += c;
        }
    }
    return out;
}

String webQuery(httpd_req_t* req, const char* key) {
    size_t len = httpd_req_get_url_query_len(req);
    if (len == 0) return "";
    char* buf = static_cast<char*>(malloc(len + 1));
    if (!buf) return "";
    String value;
    if (httpd_req_get_url_query_str(req, buf, len + 1) == ESP_OK) {
        char* val = static_cast<char*>(malloc(len + 1));
        if (val && httpd_query_key_value(buf, key, val, len + 1) == ESP_OK) {
            value = webUrlDecode(String(val));
        }
        free(val);
    }
    free(buf);
    return value;
}

String webPathAfter(httpd_req_t* req, const char* prefix) {
    String uri(req->uri);
    int q = uri.indexOf('?');
    if (q >= 0) uri = uri.substring(0, q);
    if (!uri.startsWith(prefix)) return "";
    return webUrlDecode(uri.substring(strlen(prefix)));
}

String webClientIp(httpd_req_t* req) {
    int fd = httpd_req_to_sockfd(req);
    struct sockaddr_storage addr;
    socklen_t addrLen = sizeof(addr);
    if (getpeername(fd, reinterpret_cast<struct sockaddr*>(&addr), &addrLen) != 0) return "";
    char buf[48] = {0};
    if (addr.ss_family == AF_INET) {
        struct sockaddr_in* a = reinterpret_cast<struct sockaddr_in*>(&addr);
        inet_ntop(AF_INET, &a->sin_addr, buf, sizeof(buf));
    }
#if LWIP_IPV6
    else if (addr.ss_family == AF_INET6) {
        struct sockaddr_in6* a = reinterpret_cast<struct sockaddr_in6*>(&addr);
        // IPv4 clients show up as ::ffff:a.b.c.d
        const uint8_t* b = reinterpret_cast<const uint8_t*>(&a->sin6_addr);
        bool mapped = true;
        for (int i = 0; i < 10; i++)
            if (b[i] != 0) mapped = false;
        if (mapped && b[10] == 0xff && b[11] == 0xff) {
            snprintf(buf, sizeof(buf), "%u.%u.%u.%u", b[12], b[13], b[14], b[15]);
        } else {
            inet_ntop(AF_INET6, &a->sin6_addr, buf, sizeof(buf));
        }
    }
#endif
    return String(buf);
}

bool webReadJson(httpd_req_t* req, JsonDocument& doc, size_t maxLen) {
    if (req->content_len == 0) {
        webSendError(req, 400, "bad_request", "JSON body expected");
        return false;
    }
    if (req->content_len > maxLen) {
        webSendError(req, 413, "too_large", "Body is too large");
        return false;
    }
    String body;
    body.reserve(req->content_len);
    char buf[256];
    size_t remaining = req->content_len;
    while (remaining > 0) {
        int n = httpd_req_recv(req, buf, remaining < sizeof(buf) ? remaining : sizeof(buf));
        if (n == HTTPD_SOCK_ERR_TIMEOUT) continue;
        if (n <= 0) {
            webSendError(req, 400, "bad_request", "Body was cut off");
            return false;
        }
        body.concat(buf, n);
        remaining -= n;
    }
    if (deserializeJson(doc, body) != DeserializationError::Ok || !doc.is<JsonObject>()) {
        webSendError(req, 400, "bad_json", "Body is not a JSON object");
        return false;
    }
    return true;
}

static void setApiHeaders(httpd_req_t* req) {
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    httpd_resp_set_hdr(req, "X-Content-Type-Options", "nosniff");
}

esp_err_t webSendJson(httpd_req_t* req, int status, const JsonDocument& doc) {
    String out;
    serializeJson(doc, out);
    httpd_resp_set_status(req, webStatusText(status));
    httpd_resp_set_type(req, "application/json");
    setApiHeaders(req);
    return httpd_resp_send(req, out.c_str(), out.length());
}

esp_err_t webSendOk(httpd_req_t* req) {
    JsonDocument doc;
    doc["ok"] = true;
    return webSendJson(req, 200, doc);
}

esp_err_t webSendError(httpd_req_t* req, int status, const char* code, const String& message) {
    JsonDocument doc;
    doc["error"]["code"] = String(code);
    doc["error"]["message"] = message.length() ? message : String(code);
    return webSendJson(req, status, doc);
}
