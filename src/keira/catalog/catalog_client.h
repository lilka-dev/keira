#pragma once

#include <Arduino.h>
#include <functional>
#include <vector>

#include "keira/wallpaper_files.h"

// Catalog of apps and wallpapers at catalog.lilka.dev, shared by the LilCatalog app and the web API.
// Installed items live on the SD card:
//   /sd/lilcatalog/<id>/...                  apps (legacy layout, the launcher scans its manifests)
//   /sd/lilcatalog/manifests/<id>.json
//   /sd/lilcatalog/wallpapers/<id>/...       wallpapers
//   /sd/lilcatalog/wallpapers/manifests/<id>.json

#define CATALOG_BASE_URL "https://catalog.lilka.dev"
#define CATALOG_SD_DIR   "/sd/lilcatalog"

// Cache folders (relative to category folder)
#define CATALOG_ICON_CACHE_FOLDER           "/icons"
#define CATALOG_MANIFEST_CACHE_FOLDER       "/manifests"
#define CATALOG_SHORT_MANIFEST_CACHE_FOLDER "/short_manifests"

// Home screen Lua wallpaper loaded by launcher
#define CATALOG_WALLPAPER_LUA_PATH KEIRA_WALLPAPER_LUA_PATH

// HTTP timeouts in milliseconds
#define CATALOG_HTTP_TIMEOUT       10000
#define CATALOG_HTTP_TIMEOUT_SHORT 5000 // For small files like short manifests
#define CATALOG_JSON_MAX           65536
#define CATALOG_WRITE_ATTEMPTS     3
#define CATALOG_LISTING_MAX        (512 * 1024) // listing.json has every item of a kind

// Execution file types
typedef enum { EXEC_TYPE_UNKNOWN, EXEC_TYPE_LUA, EXEC_TYPE_BINARY, EXEC_TYPE_ARCHIVE, EXEC_TYPE_IMAGE } ExecutionType;

// Catalog categories
typedef enum { CATALOG_CATEGORY_APPS, CATALOG_CATEGORY_WALLPAPERS } CatalogCategory;

// Source info
typedef struct {
    String type; // "git"
    String origin; // Repository URL
} catalog_source;

// File info (for entryfile and files array)
typedef struct {
    ExecutionType type;
    String location;
    String description; // Optional description for additional files
} catalog_file;

// App entry from manifest
typedef struct {
    String id;
    CatalogCategory category = CATALOG_CATEGORY_APPS;
    String name;
    String short_description;
    String description;
    String author;
    String icon;
    String icon_min;
    catalog_source sources;
    catalog_file entryfile; // Main entry file
    std::vector<catalog_file> files; // Additional files
} catalog_entry;

typedef enum {
    CATALOG_OK,
    CATALOG_ERR_NETWORK, // detail: HTTP status or esp error
    CATALOG_ERR_IO, // SD card write failed
    CATALOG_ERR_NO_ENTRY, // manifest has no entry file
    CATALOG_ERR_BAD_MANIFEST,
    CATALOG_ERR_NOT_INSTALLED,
} CatalogError;

// An installed item with a newer version in the catalog
typedef struct {
    catalog_entry entry; // installed manifest
    String installed; // version on Lilka, "" if it was installed before versions were recorded
    String latest; // version in the catalog
} catalog_update;

// Called while downloading: file name, bytes done, total bytes (0 if unknown)
typedef std::function<void(const String& file, size_t done, size_t total)> CatalogProgress;

class CatalogClient {
public:
    // Category <-> "apps" / "wallpapers" used in URLs and the web API
    static const char* categoryName(CatalogCategory cat);
    static bool parseCategory(const String& name, CatalogCategory& out);
    static String categoryUrl(CatalogCategory cat);
    // Canonical folders on SD
    static String categoryDir(CatalogCategory cat);
    static String entryDir(CatalogCategory cat, const String& id);
    static String manifestCachePath(CatalogCategory cat, const String& id);
    static String versionPath(CatalogCategory cat, const String& id);
    static String entryFilePath(const catalog_entry& entry);

    // Ids and file names come from the network and become SD paths: no slashes, no leading dot, no control chars
    static bool isSafeName(const String& name);
    // Name as a URL path segment
    static String urlSegment(const String& name);

    // HTTPS with certificate check. Body up to maxLen bytes, empty string on failure
    static String httpGet(const String& url, int timeoutMs = CATALOG_HTTP_TIMEOUT, size_t maxLen = CATALOG_JSON_MAX);
    // Reads up to bufferSize bytes of the body into buffer
    static bool httpGetBinary(const String& url, uint8_t* buffer, size_t bufferSize, size_t* bytesRead);
    // Downloads into path through a temporary file, so a failed download doesn't leave a broken file
    static CatalogError download(
        const String& url, const String& path, const CatalogProgress& progress, String& detail
    );

    static ExecutionType parseExecutionType(const String& typeStr);
    static ExecutionType detectTypeByExtension(const String& location);
    // Manifest type, or the extension when the manifest says archive/unknown (some entries are mislabeled)
    static ExecutionType effectiveType(const catalog_entry& entry);
    static bool parseManifest(const String& json, catalog_entry& entry);

    // Downloads entry file and extra files of an entry whose manifest is already parsed, then caches the manifest
    static CatalogError installEntry(const catalog_entry& entry, const CatalogProgress& progress, String& detail);
    // Fetches the manifest and installs. entry is filled from the manifest
    static CatalogError install(
        CatalogCategory cat, const String& id, catalog_entry& entry, const CatalogProgress& progress, String& detail
    );
    // Removes files of an installed entry and its cached manifest
    static bool removeEntry(const catalog_entry& entry);
    static CatalogError remove(CatalogCategory cat, const String& id);

    static bool isInstalled(const catalog_entry& entry);
    // Reads the cached manifest of an installed entry
    static bool readInstalled(CatalogCategory cat, const String& id, catalog_entry& entry);
    // Version recorded at install ("" if unknown, e.g. installed by older firmware)
    static String installedVersion(CatalogCategory cat, const String& id);
    // Install time (mtime of the cached manifest), 0 if unknown
    static uint32_t installedAt(CatalogCategory cat, const String& id);
    // Latest approved version from the catalog's versions.json, "" if unavailable
    static String latestVersion(CatalogCategory cat, const String& id);
    static bool isVersion(const String& version);
    // Orders versions like the catalog API: 1.10 > 1.9 > 1.9-beta, "v" and "+build" ignored.
    // Returns -1, 0 or 1, or 2 when either side isn't a dotted version
    static int compareVersions(const String& a, const String& b);
    // Installed items with a newer version in the catalog. Reads listing.json, one request per kind
    static CatalogError findUpdates(std::vector<catalog_update>& out, String& detail);
    static std::vector<catalog_entry> listInstalled(CatalogCategory cat);

private:
    static bool makeDirs(const String& path, String& detail);
    // "<what>: <strerror(errno)>", also logged
    static String ioError(const String& what);
    static bool writeText(const String& path, const String& text);
    static bool sameFile(const String& a, const String& b);
    static String readText(const String& path, size_t maxLen = CATALOG_JSON_MAX);
};
