#include "catalog_client.h"

#include <algorithm>
#include <dirent.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <ArduinoJson.h>
#include <esp_http_client.h>
#include <lilka.h>

#include "keira/ksystem.h"
#include "keira/utils/defer.h"
#include "keira/utils/mem.h"
#include "keira/utils/string.h"

// Arduino WiFiClientSecure ships its own esp_crt_bundle.h which shadows esp-idf one,
// so declare esp-idf certificate bundle hook directly
extern "C" esp_err_t esp_crt_bundle_attach(void* conf);

#define CATALOG_RX_BUFFER       4096
#define CATALOG_TX_BUFFER       1024
#define CATALOG_MAX_REDIRECTS   4
#define CATALOG_DOWNLOAD_BUFFER 4096

//============================================================================
// Names and paths
//============================================================================

const char* CatalogClient::categoryName(CatalogCategory cat) {
    return cat == CATALOG_CATEGORY_WALLPAPERS ? "wallpapers" : "apps";
}

bool CatalogClient::parseCategory(const String& name, CatalogCategory& out) {
    if (name == "apps") {
        out = CATALOG_CATEGORY_APPS;
        return true;
    }
    if (name == "wallpapers") {
        out = CATALOG_CATEGORY_WALLPAPERS;
        return true;
    }
    return false;
}

String CatalogClient::categoryUrl(CatalogCategory cat) {
    return String(CATALOG_BASE_URL) + "/" + categoryName(cat);
}

String CatalogClient::categoryDir(CatalogCategory cat) {
    // Apps keep legacy layout in catalog root, launcher scans its manifests
    return cat == CATALOG_CATEGORY_WALLPAPERS ? CATALOG_SD_DIR "/wallpapers" : CATALOG_SD_DIR;
}

String CatalogClient::entryDir(CatalogCategory cat, const String& id) {
    return categoryDir(cat) + "/" + id;
}

String CatalogClient::manifestCachePath(CatalogCategory cat, const String& id) {
    return categoryDir(cat) + CATALOG_MANIFEST_CACHE_FOLDER "/" + id + ".json";
}

String CatalogClient::entryFilePath(const catalog_entry& entry) {
    return entryDir(entry.category, entry.id) + "/" + entry.entryfile.location;
}

bool CatalogClient::isSafeName(const String& name) {
    // Real ids and file names have Cyrillic, "(", "%2B"..., so only reject what could leave the folder
    if (name.length() == 0 || name.length() > 128 || name[0] == '.') return false;
    for (size_t i = 0; i < name.length(); i++) {
        uint8_t c = name[i];
        if (c < 0x20 || c == 0x7f || c == '/' || c == '\\' || c == ':') return false;
    }
    return true;
}

String CatalogClient::urlSegment(const String& name) {
    // Names are used in URLs as they are, like the catalog does ("%2B" stays). Encode the rest
    static const char hex[] = "0123456789ABCDEF";
    String out;
    for (size_t i = 0; i < name.length(); i++) {
        uint8_t c = name[i];
        bool keep = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                    strchr("-._~%!$&'()*+,;=@", c) != NULL;
        if (keep && c != 0) {
            out += static_cast<char>(c);
        } else {
            out += '%';
            out += hex[c >> 4];
            out += hex[c & 0x0f];
        }
    }
    return out;
}

//============================================================================
// HTTP
//============================================================================

// Opens url and follows redirects. Returns NULL on failure, status is set when the server answered
static esp_http_client_handle_t openUrl(const String& url, int timeoutMs, int& status, String* why = NULL) {
    status = 0;
    esp_http_client_config_t config = {};
    config.url = url.c_str();
    config.crt_bundle_attach = esp_crt_bundle_attach;
    config.timeout_ms = timeoutMs;
    config.buffer_size = CATALOG_RX_BUFFER;
    config.buffer_size_tx = CATALOG_TX_BUFFER;
    config.user_agent = "Lilka";

    esp_http_client_handle_t client = esp_http_client_init(&config);
    if (!client) return NULL;

    esp_err_t err = ESP_OK;
    for (int i = 0; i <= CATALOG_MAX_REDIRECTS; i++) {
        err = esp_http_client_open(client, 0);
        if (err != ESP_OK) break;
        esp_http_client_fetch_headers(client);
        status = esp_http_client_get_status_code(client);
        if (status == 301 || status == 302 || status == 303 || status == 307 || status == 308) {
            esp_http_client_set_redirection(client);
            esp_http_client_close(client);
            continue;
        }
        if (status == 200) return client;
        break;
    }
    String reason = status ? "HTTP " + String(status) : String(esp_err_to_name(err));
    lilka::serial.err(
        "Catalog: GET %s failed: %s, internal RAM %u free, largest block %u",
        url.c_str(),
        reason.c_str(),
        heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
        heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)
    );
    if (why) *why = reason;
    esp_http_client_close(client);
    esp_http_client_cleanup(client);
    return NULL;
}

static void closeUrl(esp_http_client_handle_t client) {
    esp_http_client_close(client);
    esp_http_client_cleanup(client);
}

String CatalogClient::httpGet(const String& url, int timeoutMs, size_t maxLen) {
    int status;
    esp_http_client_handle_t client = openUrl(url, timeoutMs, status);
    if (!client) return "";

    String body;
    char buf[512];
    int n;
    while ((n = esp_http_client_read(client, buf, sizeof(buf))) > 0) {
        if (body.length() + n > maxLen) {
            body = "";
            break;
        }
        body.concat(buf, n);
    }
    bool complete = n == 0 && esp_http_client_is_complete_data_received(client);
    closeUrl(client);
    return complete ? body : "";
}

bool CatalogClient::httpGetBinary(const String& url, uint8_t* buffer, size_t bufferSize, size_t* bytesRead) {
    *bytesRead = 0;
    int status;
    esp_http_client_handle_t client = openUrl(url, CATALOG_HTTP_TIMEOUT, status);
    if (!client) return false;
    while (*bytesRead < bufferSize) {
        int n = esp_http_client_read(client, reinterpret_cast<char*>(buffer) + *bytesRead, bufferSize - *bytesRead);
        if (n <= 0) break;
        *bytesRead += n;
    }
    closeUrl(client);
    return true;
}

CatalogError CatalogClient::download(
    const String& url, const String& path, const CatalogProgress& progress, String& detail
) {
    // Internal RAM is what TLS runs short of (certificate checks need ~50 KB of it), so the buffer goes to PSRAM
    char* buf = static_cast<char*>(heap_caps_malloc(CATALOG_DOWNLOAD_BUFFER, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
    if (!buf) buf = static_cast<char*>(malloc(CATALOG_DOWNLOAD_BUFFER));
    if (!buf) {
        detail = "no memory for download buffer";
        return CATALOG_ERR_IO;
    }
    Defer freeBuf([buf]() { free(buf); });

    int status;
    esp_http_client_handle_t client = openUrl(url, CATALOG_HTTP_TIMEOUT, status, &detail);
    if (!client) return CATALOG_ERR_NETWORK;
    Defer close([client]() { closeUrl(client); });

    if (!makeDirs(path.substring(0, path.lastIndexOf('/')), detail)) return CATALOG_ERR_IO;
    String tmp = path + ".part";
    FILE* file = fopen(tmp.c_str(), "wb");
    if (!file) {
        detail = ioError("open " + tmp);
        return CATALOG_ERR_IO;
    }

    int64_t total = esp_http_client_get_content_length(client);
    String name = path.substring(path.lastIndexOf('/') + 1);

    size_t done = 0;
    size_t fill = 0;
    size_t committed = 0; // bytes safely in the file
    CatalogError result = CATALOG_OK;
    int n;

    // The SD card shares its bus and driver with everything else: when another task uses it at the same
    // moment (an app saving state, the display), a write can time out with EIO. FATFS then marks the open
    // file as broken, so reopen it and write the same block again; the data is still in the buffer
    auto writeBlock = [&](size_t len) -> bool {
        for (int attempt = 1; attempt <= CATALOG_WRITE_ATTEMPTS; attempt++) {
            if (file && fwrite(buf, 1, len, file) == len) {
                committed += len;
                return true;
            }
            detail = ioError("write " + name + " at " + String(committed));
            if (attempt == CATALOG_WRITE_ATTEMPTS) break;
            if (file) fclose(file);
            vTaskDelay(pdMS_TO_TICKS(200 * attempt));
            file = fopen(tmp.c_str(), "r+b");
            if (file && fseek(file, committed, SEEK_SET) != 0) {
                fclose(file);
                file = NULL;
            }
        }
        return false;
    };

    // Fill the buffer completely before writing: whole blocks keep file offsets sector-aligned
    while ((n = esp_http_client_read(client, buf + fill, CATALOG_DOWNLOAD_BUFFER - fill)) > 0) {
        fill += n;
        done += n;
        if (fill == CATALOG_DOWNLOAD_BUFFER) {
            if (!writeBlock(fill)) {
                result = CATALOG_ERR_IO;
                break;
            }
            fill = 0;
        }
        if (progress) progress(name, done, total > 0 ? total : 0);
    }
    if (result == CATALOG_OK && fill > 0 && !writeBlock(fill)) {
        result = CATALOG_ERR_IO;
    }
    if (result == CATALOG_OK && (n < 0 || !esp_http_client_is_complete_data_received(client))) {
        detail = "download cut off at " + String(done);
        result = CATALOG_ERR_NETWORK;
    }
    if (!file) {
        if (result == CATALOG_OK) result = CATALOG_ERR_IO;
    } else if (fclose(file) != 0 && result == CATALOG_OK) {
        detail = ioError("close " + name);
        result = CATALOG_ERR_IO;
    }

    if (result == CATALOG_OK) {
        unlink(path.c_str());
        if (rename(tmp.c_str(), path.c_str()) != 0) {
            detail = ioError("rename " + name);
            result = CATALOG_ERR_IO;
        }
    }
    if (result != CATALOG_OK) unlink(tmp.c_str());
    return result;
}

//============================================================================
// Manifests
//============================================================================

ExecutionType CatalogClient::parseExecutionType(const String& typeStr) {
    if (typeStr == "lua") return EXEC_TYPE_LUA;
    if (typeStr == "binary") return EXEC_TYPE_BINARY;
    if (typeStr == "archive") return EXEC_TYPE_ARCHIVE;
    if (typeStr == "image") return EXEC_TYPE_IMAGE;
    return EXEC_TYPE_UNKNOWN;
}

ExecutionType CatalogClient::detectTypeByExtension(const String& location) {
    String loc = location;
    loc.toLowerCase();
    if (loc.endsWith(".lua")) return EXEC_TYPE_LUA;
    if (loc.endsWith(".bin")) return EXEC_TYPE_BINARY;
    if (loc.endsWith(".zip") || loc.endsWith(".tar") || loc.endsWith(".gz")) return EXEC_TYPE_ARCHIVE;
    if (loc.endsWith(".png") || loc.endsWith(".jpg") || loc.endsWith(".jpeg") || loc.endsWith(".gif") ||
        loc.endsWith(".bmp"))
        return EXEC_TYPE_IMAGE;
    return EXEC_TYPE_UNKNOWN;
}

ExecutionType CatalogClient::effectiveType(const catalog_entry& entry) {
    ExecutionType type = entry.entryfile.type;
    if (type == EXEC_TYPE_ARCHIVE || type == EXEC_TYPE_UNKNOWN) {
        ExecutionType detected = detectTypeByExtension(entry.entryfile.location);
        if (detected != EXEC_TYPE_UNKNOWN && detected != EXEC_TYPE_ARCHIVE) type = detected;
    }
    return type;
}

bool CatalogClient::parseManifest(const String& json, catalog_entry& entry) {
    JsonDocument doc(&spiRamAllocator);
    if (deserializeJson(doc, json)) return false;

    entry.name = doc["name"].as<String>();
    entry.short_description = doc["short_description"].as<String>();
    entry.description = doc["description"].as<String>();
    entry.author = doc["author"].as<String>();
    entry.icon = doc["icon"].as<String>();
    entry.icon_min = doc["icon_min"].as<String>();

    if (doc.containsKey("sources")) {
        entry.sources.type = doc["sources"]["type"].as<String>();
        if (doc["sources"].containsKey("location")) {
            entry.sources.origin = doc["sources"]["location"]["origin"].as<String>();
        }
    }

    if (doc.containsKey("entryfile")) {
        entry.entryfile.type = parseExecutionType(doc["entryfile"]["type"].as<String>());
        entry.entryfile.location = doc["entryfile"]["location"].as<String>();
    }

    entry.files.clear();
    if (doc.containsKey("files")) {
        for (JsonObject fileObj : doc["files"].as<JsonArray>()) {
            catalog_file file;
            file.type = parseExecutionType(fileObj["type"].as<String>());
            file.location = fileObj["location"].as<String>();
            if (fileObj.containsKey("description")) {
                file.description = fileObj["description"].as<String>();
            }
            entry.files.push_back(file);
        }
    }
    return true;
}

//============================================================================
// Install / remove
//============================================================================

CatalogError CatalogClient::installEntry(const catalog_entry& entry, const CatalogProgress& progress, String& detail) {
    if (!isSafeName(entry.id)) return CATALOG_ERR_BAD_MANIFEST;
    if (entry.entryfile.location.isEmpty()) return CATALOG_ERR_NO_ENTRY;
    // File names end up in SD paths, a manifest must not point outside the entry folder
    if (!isSafeName(entry.entryfile.location)) return CATALOG_ERR_BAD_MANIFEST;

    String baseUrl = categoryUrl(entry.category) + "/" + urlSegment(entry.id);
    String dir = entryDir(entry.category, entry.id);
    if (!makeDirs(dir, detail)) return CATALOG_ERR_IO;

    // A wallpaper in use is a copy (/sd/wallpaper.*): if it's this one, refresh the copy after an update
    String active = currentWallpaper();
    bool activeWallpaper =
        entry.category == CATALOG_CATEGORY_WALLPAPERS && active.length() && sameFile(entryFilePath(entry), active);

    CatalogError err =
        download(baseUrl + "/static/" + urlSegment(entry.entryfile.location), entryFilePath(entry), progress, detail);
    if (err != CATALOG_OK) return err;
    if (activeWallpaper) {
        String wallpaperErr;
        if (!setWallpaper(entryFilePath(entry), wallpaperErr)) {
            lilka::serial.err("Catalog: can't refresh wallpaper: %s", wallpaperErr.c_str());
        }
    }

    for (const catalog_file& file : entry.files) {
        if (!isSafeName(file.location)) {
            lilka::serial.err("Catalog: skipped unsafe file name in %s", entry.id.c_str());
            continue;
        }
        String fileDetail;
        // Keep going if an extra file fails, the app may still work
        String url = baseUrl + "/static/" + urlSegment(file.location);
        if (download(url, dir + "/" + file.location, progress, fileDetail) != CATALOG_OK) {
            lilka::serial.err("Catalog: failed to download %s", file.location.c_str());
        }
    }

    // Manifest in cache marks the entry as installed and works offline
    String manifest = httpGet(baseUrl + "/index.json");
    if (manifest.length() > 0) {
        if (!makeDirs(categoryDir(entry.category) + CATALOG_MANIFEST_CACHE_FOLDER, detail)) return CATALOG_ERR_IO;
        if (!writeText(manifestCachePath(entry.category, entry.id), manifest)) {
            detail = ioError("write manifest");
            return CATALOG_ERR_IO;
        }
    }

    // index.json has no version: remember the one we installed, so updates can be found later
    String version = latestVersion(entry.category, entry.id);
    if (version.length()) writeText(versionPath(entry.category, entry.id), version);
    else unlink(versionPath(entry.category, entry.id).c_str());
    return CATALOG_OK;
}

String CatalogClient::versionPath(CatalogCategory cat, const String& id) {
    return categoryDir(cat) + CATALOG_MANIFEST_CACHE_FOLDER "/" + id + ".version";
}

bool CatalogClient::isVersion(const String& version) {
    // Same rule as the catalog API: [0-9A-Za-z][0-9A-Za-z.+-]{0,31}
    if (version.length() == 0 || version.length() > 32 || !isalnum(static_cast<uint8_t>(version[0]))) return false;
    for (size_t i = 0; i < version.length(); i++) {
        char c = version[i];
        if (!isalnum(static_cast<uint8_t>(c)) && c != '.' && c != '+' && c != '-') return false;
    }
    return true;
}

String CatalogClient::latestVersion(CatalogCategory cat, const String& id) {
    String json = httpGet(categoryUrl(cat) + "/" + urlSegment(id) + "/versions.json", CATALOG_HTTP_TIMEOUT_SHORT);
    if (json.length() == 0) return "";
    JsonDocument filter;
    filter["latest"] = true;
    JsonDocument doc(&spiRamAllocator);
    if (deserializeJson(doc, json, DeserializationOption::Filter(filter))) return "";
    String version = doc["latest"] | "";
    return isVersion(version) ? version : "";
}

// "1.2.3-rc.1+build" -> numbers {1,2,3}, pre {"rc","1"}. False if it isn't a dotted version
static bool parseVersion(String v, std::vector<long>& numbers, std::vector<String>& pre) {
    numbers.clear();
    pre.clear();
    if (v.startsWith("v") || v.startsWith("V")) v = v.substring(1);
    int plus = v.indexOf('+');
    if (plus >= 0) v = v.substring(0, plus);
    int dash = v.indexOf('-');
    String core = dash >= 0 ? v.substring(0, dash) : v;
    String rest = dash >= 0 ? v.substring(dash + 1) : "";
    if (core.length() == 0 || (dash >= 0 && rest.length() == 0)) return false;
    int start = 0;
    while (true) {
        int dot = core.indexOf('.', start);
        String part = core.substring(start, dot < 0 ? core.length() : dot);
        if (part.length() == 0) return false;
        for (size_t i = 0; i < part.length(); i++)
            if (!isdigit(static_cast<uint8_t>(part[i]))) return false;
        numbers.push_back(part.toInt());
        if (dot < 0) break;
        start = dot + 1;
    }
    start = 0;
    while (rest.length()) {
        int dot = rest.indexOf('.', start);
        String part = rest.substring(start, dot < 0 ? rest.length() : dot);
        if (part.length() == 0) return false;
        pre.push_back(part);
        if (dot < 0) break;
        start = dot + 1;
    }
    return true;
}

static bool isNumber(const String& s) {
    if (s.length() == 0) return false;
    for (size_t i = 0; i < s.length(); i++)
        if (!isdigit(static_cast<uint8_t>(s[i]))) return false;
    return true;
}

int CatalogClient::compareVersions(const String& a, const String& b) {
    std::vector<long> x, y;
    std::vector<String> xp, yp;
    if (!parseVersion(a, x, xp) || !parseVersion(b, y, yp)) return 2;
    for (size_t i = 0; i < std::max(x.size(), y.size()); i++) {
        long d = (i < x.size() ? x[i] : 0) - (i < y.size() ? y[i] : 0);
        if (d) return d > 0 ? 1 : -1;
    }
    // A release is higher than its pre-releases: 1.0.0 > 1.0.0-rc.1
    if (xp.empty() && yp.empty()) return 0;
    if (xp.empty()) return 1;
    if (yp.empty()) return -1;
    for (size_t i = 0; i < std::max(xp.size(), yp.size()); i++) {
        if (i >= xp.size()) return -1;
        if (i >= yp.size()) return 1;
        bool pn = isNumber(xp[i]);
        bool qn = isNumber(yp[i]);
        if (pn && qn) {
            long d = xp[i].toInt() - yp[i].toInt();
            if (d) return d > 0 ? 1 : -1;
        } else if (pn != qn) {
            return pn ? -1 : 1;
        } else if (xp[i] != yp[i]) {
            return xp[i] < yp[i] ? -1 : 1;
        }
    }
    return 0;
}

// "2026-11-21 14:13:47" (UTC) to Unix time, 0 if it doesn't parse
static uint32_t parseUtc(const char* text) {
    int y, mo, d, h = 0, mi = 0, s = 0;
    if (!text || sscanf(text, "%d-%d-%d %d:%d:%d", &y, &mo, &d, &h, &mi, &s) < 3) return 0;
    // Days from civil (Howard Hinnant), no time zone involved
    y -= mo <= 2;
    int era = (y >= 0 ? y : y - 399) / 400;
    unsigned yoe = static_cast<unsigned>(y - era * 400);
    unsigned doy = (153 * (mo + (mo > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    long days = era * 146097L + static_cast<long>(doe) - 719468;
    return days > 0 ? static_cast<uint32_t>(days * 86400 + h * 3600 + mi * 60 + s) : 0;
}

CatalogError CatalogClient::findUpdates(std::vector<catalog_update>& out, String& detail) {
    out.clear();
    for (CatalogCategory cat : {CATALOG_CATEGORY_APPS, CATALOG_CATEGORY_WALLPAPERS}) {
        std::vector<catalog_entry> installed = listInstalled(cat);
        if (installed.empty()) continue;

        String json = httpGet(categoryUrl(cat) + "/listing.json", CATALOG_HTTP_TIMEOUT, CATALOG_LISTING_MAX);
        if (json.length() == 0) {
            detail = "listing";
            return CATALOG_ERR_NETWORK;
        }
        JsonDocument filter;
        filter["items"][0]["path"] = true;
        filter["items"][0]["version"] = true;
        filter["items"][0]["updated"] = true;
        JsonDocument doc(&spiRamAllocator);
        if (deserializeJson(doc, json, DeserializationOption::Filter(filter))) return CATALOG_ERR_BAD_MANIFEST;
        json = "";

        for (const catalog_entry& entry : installed) {
            for (JsonObject item : doc["items"].as<JsonArray>()) {
                if (entry.id != (item["path"] | "")) continue;
                String latest = item["version"] | "";
                if (!isVersion(latest)) break;
                String current = installedVersion(cat, entry.id);
                bool newer;
                if (current.length()) {
                    int c = compareVersions(latest, current);
                    newer = c == 2 ? latest != current : c > 0;
                } else {
                    // Installed before versions were recorded: newer if the catalog changed after the install.
                    // The margin covers the SD card clock being in local time
                    uint32_t at = installedAt(cat, entry.id);
                    newer = at && parseUtc(item["updated"] | "") > at + 6 * 3600;
                }
                if (newer) out.push_back({entry, current, latest});
                break;
            }
        }
    }
    return CATALOG_OK;
}

String CatalogClient::installedVersion(CatalogCategory cat, const String& id) {
    if (!isSafeName(id)) return "";
    String version = readText(versionPath(cat, id), 64);
    version.trim();
    return isVersion(version) ? version : "";
}

uint32_t CatalogClient::installedAt(CatalogCategory cat, const String& id) {
    struct stat st;
    if (!isSafeName(id) || stat(manifestCachePath(cat, id).c_str(), &st) != 0) return 0;
    return st.st_mtime > 0 ? static_cast<uint32_t>(st.st_mtime) : 0;
}

CatalogError CatalogClient::install(
    CatalogCategory cat, const String& id, catalog_entry& entry, const CatalogProgress& progress, String& detail
) {
    if (!isSafeName(id)) return CATALOG_ERR_BAD_MANIFEST;
    String json = httpGet(categoryUrl(cat) + "/" + urlSegment(id) + "/index.json");
    if (json.length() == 0) {
        detail = "manifest";
        return CATALOG_ERR_NETWORK;
    }
    entry = catalog_entry();
    entry.id = id;
    entry.category = cat;
    if (!parseManifest(json, entry)) return CATALOG_ERR_BAD_MANIFEST;
    return installEntry(entry, progress, detail);
}

bool CatalogClient::removeEntry(const catalog_entry& entry) {
    if (!isSafeName(entry.id)) return false;
    String dir = entryDir(entry.category, entry.id);

    if (isSafeName(entry.entryfile.location)) unlink(entryFilePath(entry).c_str());
    for (const catalog_file& file : entry.files) {
        if (isSafeName(file.location)) unlink((dir + "/" + file.location).c_str());
    }
    // Fails if the app keeps its own files there, they're left alone
    rmdir(dir.c_str());
    unlink(manifestCachePath(entry.category, entry.id).c_str());
    unlink(versionPath(entry.category, entry.id).c_str());
    return true;
}

CatalogError CatalogClient::remove(CatalogCategory cat, const String& id) {
    catalog_entry entry;
    if (!readInstalled(cat, id, entry)) return CATALOG_ERR_NOT_INSTALLED;
    return removeEntry(entry) ? CATALOG_OK : CATALOG_ERR_IO;
}

bool CatalogClient::isInstalled(const catalog_entry& entry) {
    struct stat st;
    return stat(entryFilePath(entry).c_str(), &st) == 0;
}

bool CatalogClient::readInstalled(CatalogCategory cat, const String& id, catalog_entry& entry) {
    if (!isSafeName(id)) return false;
    String json = readText(manifestCachePath(cat, id));
    if (json.length() == 0) return false;
    entry = catalog_entry();
    entry.id = id;
    entry.category = cat;
    return parseManifest(json, entry);
}

std::vector<catalog_entry> CatalogClient::listInstalled(CatalogCategory cat) {
    std::vector<catalog_entry> result;
    String folder = categoryDir(cat) + CATALOG_MANIFEST_CACHE_FOLDER;
    DIR* dir = opendir(folder.c_str());
    if (!dir) return result;

    std::vector<String> ids;
    const struct dirent* ent;
    while ((ent = readdir(dir)) != NULL) {
        String name = ent->d_name;
        if (name.endsWith(".json")) ids.push_back(name.substring(0, name.length() - 5));
    }
    closedir(dir);

    for (const String& id : ids) {
        catalog_entry entry;
        // Installed only if the entry folder is there too
        struct stat st;
        if (stat(entryDir(cat, id).c_str(), &st) != 0) continue;
        if (readInstalled(cat, id, entry)) result.push_back(entry);
    }
    return result;
}

//============================================================================
// Files
//============================================================================

bool CatalogClient::makeDirs(const String& path, String& detail) {
    // Mount points ("/sd") can't be stat()ed or created, they're just there
    int slash = path.lastIndexOf('/');
    if (slash <= 0) return true;
    struct stat st;
    if (stat(path.c_str(), &st) == 0) {
        if (S_ISDIR(st.st_mode)) return true;
        detail = path + " is a file";
        return false;
    }
    if (!makeDirs(path.substring(0, slash), detail)) return false;
    if (mkdir(path.c_str(), 0777) == 0 || (stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode))) return true;
    detail = ioError("mkdir " + path);
    return false;
}

String CatalogClient::ioError(const String& what) {
    String text = what + ": " + strerror(errno) +
                  StringFormat(
                      " (internal RAM %u free, largest block %u)",
                      heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                      heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)
                  );
    lilka::serial.err("Catalog: %s", text.c_str());
    return text;
}

bool CatalogClient::sameFile(const String& a, const String& b) {
    FILE* fa = fopen(a.c_str(), "rb");
    if (!fa) return false;
    Defer closeA([fa]() { fclose(fa); });
    FILE* fb = fopen(b.c_str(), "rb");
    if (!fb) return false;
    Defer closeB([fb]() { fclose(fb); });
    char ba[256], bb[256];
    while (true) {
        size_t na = fread(ba, 1, sizeof(ba), fa);
        size_t nb = fread(bb, 1, sizeof(bb), fb);
        if (na != nb || memcmp(ba, bb, na) != 0) return false;
        if (na == 0) return true;
    }
}

bool CatalogClient::writeText(const String& path, const String& text) {
    FILE* file = fopen(path.c_str(), "wb");
    if (!file) return false;
    bool ok = fwrite(text.c_str(), 1, text.length(), file) == text.length();
    return fclose(file) == 0 && ok;
}

String CatalogClient::readText(const String& path, size_t maxLen) {
    FILE* file = fopen(path.c_str(), "rb");
    if (!file) return "";
    Defer closeFile([file]() { fclose(file); });
    String text;
    char buf[512];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), file)) > 0) {
        if (text.length() + n > maxLen) return "";
        text.concat(buf, n);
    }
    return text;
}
