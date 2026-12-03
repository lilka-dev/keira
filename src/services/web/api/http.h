#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <esp_http_server.h>

// Small helpers shared by all web API routes

#define WEB_JSON_BODY_MAX 2048

// Header value, empty if missing or too long
String webHeader(httpd_req_t* req, const char* name);
// URL-decoded query parameter, empty if missing
String webQuery(httpd_req_t* req, const char* key);
// Path after given prefix, e.g. "/api/v1/jobs/" -> "<id>". Query string is cut off
String webPathAfter(httpd_req_t* req, const char* prefix);
// Remote IPv4 address as text
String webClientIp(httpd_req_t* req);
// Reads a JSON body up to maxLen bytes. On failure sends a 400/413 reply and returns false
bool webReadJson(httpd_req_t* req, JsonDocument& doc, size_t maxLen = WEB_JSON_BODY_MAX);

// Replies. Every API reply is JSON with no-store caching
esp_err_t webSendJson(httpd_req_t* req, int status, const JsonDocument& doc);
esp_err_t webSendOk(httpd_req_t* req);
// Sends {"error":{"code":...,"message":...}}
esp_err_t webSendError(httpd_req_t* req, int status, const char* code, const String& message = "");

const char* webStatusText(int status);
String webUrlDecode(const String& s);
