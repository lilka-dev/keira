#include "keira/wallpaper_files.h"

#include <unistd.h>
#include <sys/stat.h>

#include "keira/utils/defer.h"

static const char* const IMAGE_PATHS[] = KEIRA_WALLPAPER_IMAGE_PATHS;

static bool exists(const char* path) {
    struct stat st;
    return stat(path, &st) == 0;
}

static bool copyFile(const String& from, const String& to) {
    FILE* src = fopen(from.c_str(), "rb");
    if (!src) return false;
    Defer closeSrc([src]() { fclose(src); });

    String tmp = to + ".part";
    FILE* dst = fopen(tmp.c_str(), "wb");
    if (!dst) return false;

    char buf[1024];
    bool ok = true;
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), src)) > 0) {
        if (fwrite(buf, 1, n, dst) != n) {
            ok = false;
            break;
        }
    }
    ok = fclose(dst) == 0 && ok;
    if (ok) {
        unlink(to.c_str());
        ok = rename(tmp.c_str(), to.c_str()) == 0;
    }
    if (!ok) unlink(tmp.c_str());
    return ok;
}

bool setWallpaper(const String& path, String& err) {
    String lower = path;
    lower.toLowerCase();
    String ext = lower.substring(lower.lastIndexOf('.') + 1);

    String target;
    if (ext == "lua") {
        target = KEIRA_WALLPAPER_LUA_PATH;
    } else {
        for (const char* image : IMAGE_PATHS) {
            if (String(image).endsWith("." + ext)) target = image;
        }
    }
    if (target.length() == 0) {
        err = "unsupported";
        return false;
    }
    if (!exists(path.c_str())) {
        err = "not_found";
        return false;
    }
    if (path == target) return true;

    if (!copyFile(path, target)) {
        err = "io_error";
        return false;
    }
    // Leave only the new one, otherwise the launcher could keep showing another file
    if (target != KEIRA_WALLPAPER_LUA_PATH) unlink(KEIRA_WALLPAPER_LUA_PATH);
    for (const char* image : IMAGE_PATHS) {
        if (target != image) unlink(image);
    }
    return true;
}

bool clearWallpaper() {
    bool ok = true;
    if (exists(KEIRA_WALLPAPER_LUA_PATH) && unlink(KEIRA_WALLPAPER_LUA_PATH) != 0) ok = false;
    for (const char* image : IMAGE_PATHS) {
        if (exists(image) && unlink(image) != 0) ok = false;
    }
    return ok;
}

String currentWallpaper() {
    if (exists(KEIRA_WALLPAPER_LUA_PATH)) return KEIRA_WALLPAPER_LUA_PATH;
    for (const char* image : IMAGE_PATHS) {
        if (exists(image)) return image;
    }
    return "";
}
