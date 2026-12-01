#include "routes.h"

#include <lilka.h>

void registerWebRoutes(WebService& web) {
    registerAuthRoutes(web);
    registerSystemRoutes(web);
    registerFsRoutes(web);
    registerAppRoutes(web);
    registerPageRoutes(web);
}

static bool startsWithRoot(const String& path, const char* root) {
    size_t len = strlen(root);
    return path.startsWith(root) && (path.length() == len || path[len] == '/');
}

bool webCanonicalPath(const String& in, String& out) {
    if (in.length() == 0 || in.length() > 255 || in[0] != '/') return false;

    String result;
    int start = 1;
    while (start <= static_cast<int>(in.length())) {
        int end = in.indexOf('/', start);
        if (end < 0) end = in.length();
        String segment = in.substring(start, end);
        start = end + 1;

        if (segment.length() == 0 || segment == ".") continue;
        if (segment == "..") return false;
        for (size_t i = 0; i < segment.length(); i++) {
            char c = segment[i];
            if (static_cast<uint8_t>(c) < 0x20 || c == '\\') return false;
        }
        result += "/";
        result += segment;
    }

    if (!startsWithRoot(result, LILKA_SD_ROOT) && !startsWithRoot(result, LILKA_SPIFFS_ROOT)) return false;
    if (startsWithRoot(result, LILKA_SD_ROOT) && !lilka::fileutils.isSDAvailable()) return false;
    out = result;
    return true;
}

bool webIsRootPath(const String& path) {
    return path == LILKA_SD_ROOT || path == LILKA_SPIFFS_ROOT;
}
