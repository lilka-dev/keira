#pragma once

#include "services/web/web.h"

// Registers every route. Called once, before the server starts
void registerWebRoutes(WebService& web);

void registerAuthRoutes(WebService& web);
void registerSystemRoutes(WebService& web);
void registerFsRoutes(WebService& web);
void registerAppRoutes(WebService& web);
// Static pages go last: they end with a catch-all GET
void registerPageRoutes(WebService& web);

// Opens the file with the right app through the launch slot and replies with a job (202) or an error.
// binOnly limits it to firmware images (/system/multiboot)
esp_err_t webLaunchPath(WebService& web, httpd_req_t* req, const String& rawPath, bool binOnly);

// Runs in the job worker task
void runInstallJob(WebService& web, const WebJob& job);

// Validates a path from a client and makes it canonical.
// Only /sd/... and /spiffs/... are allowed, ".." is rejected. Returns false if the path is not allowed
bool webCanonicalPath(const String& in, String& out);
// True for "/sd" and "/spiffs" themselves
bool webIsRootPath(const String& path);
