#include "fs.h"

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <esp_spiffs.h>
#include <ff.h>

bool FsExists(const char* path) {
    if (!path) return false;
    struct stat st;
    if (stat(path, &st) == 0) return true;
    // Mount points don't stat(), but they can be opened as directories
    DIR* dir = opendir(path);
    if (!dir) return false;
    closedir(dir);
    return true;
}

bool FsMakeDir(const char* path) {
    if (!path) return false;
    struct stat st;
    if (stat(path, &st) == 0) return S_ISDIR(st.st_mode);
    DIR* dir = opendir(path);
    if (dir) {
        closedir(dir);
        return true;
    }
    return mkdir(path, 0777) == 0;
}

bool FsRemoveFile(const char* path) {
    struct stat st;
    if (!path || stat(path, &st) != 0 || !S_ISREG(st.st_mode)) return false;
    return unlink(path) == 0;
}

bool FsRemoveDir(const char* path) {
    struct stat st;
    if (!path || stat(path, &st) != 0 || !S_ISDIR(st.st_mode)) return false;
    return rmdir(path) == 0;
}

bool FsMakePath(const char* path) {
    if (!path || path[0] != '/') return false;
    // Same as the SDK: whatever is there already is good enough
    if (FsExists(path)) return true;

    // Drop trailing slashes: "/sd/a/b//" -> "/sd/a/b"
    String full = path;
    while (full.length() > 1 && full[full.length() - 1] == '/') {
        full.remove(full.length() - 1);
    }

    // The first component is the mount point, it is never created here
    int sep = full.indexOf('/', 1);
    if (sep < 0) return false;

    while (true) {
        int next = full.indexOf('/', sep + 1);
        // next == sep + 1 is an empty component ("//"), nothing to create
        if (next != sep + 1) {
            String prefix = next < 0 ? full : full.substring(0, next);
            if (!FsMakeDir(prefix.c_str())) {
                lilka::serial.err("FsMakePath: failed to create directory: %s", prefix.c_str());
                return false;
            }
        }
        if (next < 0) break;
        sep = next;
    }
    return true;
}

FILE* FsOpenCreate(const char* path, const char* mode) {
    if (!path || !mode) return NULL;
    if (mode[0] != 'r') {
        const char* slash = strrchr(path, '/');
        if (slash && slash != path) {
            String parent = String(path).substring(0, slash - path);
            if (!FsMakePath(parent.c_str())) return NULL;
        }
    }
    return fopen(path, mode);
}

// Only files and directories are listed, same as Arduino's File::openNextFile()
static bool isListed(const struct dirent* entry) {
    return entry->d_type == DT_REG || entry->d_type == DT_DIR;
}

uint32_t FsEntryCount(const char* path) {
    DIR* dir = opendir(lilka::fileutils.stripPath(path).c_str());
    // Below we assume if folder can't be open then it has zero files
    if (!dir) {
        lilka::serial.err("FsEntryCount: failed to open directory: %s (%s)", path, strerror(errno));
        return 0;
    }
    uint32_t count = 0;
    while (const struct dirent* entry = readdir(dir)) {
        if (isListed(entry)) count++;
    }
    closedir(dir);
    return count;
}

size_t FsListDir(const char* path, lilka::Entry entries[]) {
    DIR* dir = opendir(lilka::fileutils.stripPath(path).c_str());
    if (!dir) {
        lilka::serial.err("FsListDir: failed to open directory: %s (%s)", path, strerror(errno));
        return static_cast<size_t>(-1);
    }
    size_t count = 0;
    while (const struct dirent* entry = readdir(dir)) {
        if (!isListed(entry)) continue;
        entries[count].name = entry->d_name;
        entries[count].type = entry->d_type == DT_DIR ? lilka::ENT_DIRECTORY : lilka::ENT_FILE;
        count++;
    }
    closedir(dir);
    // Directories first, then by name
    std::sort(entries, entries + count, [](const lilka::Entry& a, const lilka::Entry& b) {
        bool aDir = a.type == lilka::ENT_DIRECTORY;
        bool bDir = b.type == lilka::ENT_DIRECTORY;
        if (aDir != bDir) return aDir;
        return a.name.compareTo(b.name) < 0;
    });
    return count;
}

// FAT volume sizes, the way Arduino's SDFS::totalBytes() / usedBytes() count them
static bool fatInfo(uint64_t& total, uint64_t& used) {
    FATFS* fat = NULL;
    DWORD freeClusters = 0;
    // The SD card is the only FAT volume, so it is FatFs drive 0 (the SDK relies on it too: f_mkfs(LILKA_SD_ROOT, ...))
    if (f_getfree("0:", &freeClusters, &fat) != FR_OK || !fat) return false;
#if FF_MAX_SS != FF_MIN_SS
    const uint64_t sectorSize = fat->ssize;
#else
    const uint64_t sectorSize = FF_MIN_SS;
#endif
    const uint64_t clusters = fat->n_fatent - 2;
    total = static_cast<uint64_t>(fat->csize) * clusters * sectorSize;
    used = static_cast<uint64_t>(fat->csize) * (clusters - fat->free_clst) * sectorSize;
    return true;
}

static bool volumeInfo(const char* mountPoint, uint64_t& total, uint64_t& used) {
    total = 0;
    used = 0;
    if (!mountPoint) return false;
    if (strcmp(mountPoint, LILKA_SD_ROOT) == 0) return fatInfo(total, used);
    if (strcmp(mountPoint, LILKA_SPIFFS_ROOT) == 0) {
        size_t spiffsTotal = 0;
        size_t spiffsUsed = 0;
        // NULL is the default partition, that's what SPIFFS.begin() mounts
        if (esp_spiffs_info(NULL, &spiffsTotal, &spiffsUsed) != ESP_OK) return false;
        total = spiffsTotal;
        used = spiffsUsed;
        return true;
    }
    return false;
}

uint64_t FsTotalBytes(const char* mountPoint) {
    uint64_t total = 0;
    uint64_t used = 0;
    return volumeInfo(mountPoint, total, used) ? total : 0;
}

uint64_t FsUsedBytes(const char* mountPoint) {
    uint64_t total = 0;
    uint64_t used = 0;
    return volumeInfo(mountPoint, total, used) ? used : 0;
}

size_t FsFileSize(FILE* file) {
    struct stat st;
    if (!file || fstat(fileno(file), &st) != 0) return 0;
    return st.st_size;
}

size_t FsFileSize(const char* dir, const char* name) {
    if (!dir || !name) return 0;
    struct stat st;
    if (stat(lilka::fileutils.joinPath(dir, name).c_str(), &st) != 0 || !S_ISREG(st.st_mode)) return 0;
    return st.st_size;
}

String FsReadString(FILE* file) {
    String result;
    if (!file) return result;
    long position = ftell(file);
    size_t size = FsFileSize(file);
    if (position >= 0 && size > static_cast<size_t>(position)) {
        result.reserve(size - position);
    }
    char buffer[256];
    size_t count;
    while ((count = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        if (!result.concat(buffer, count)) {
            // A String can't hold more than 64KB, take as much as fits, same as File::readString() did
            for (size_t i = 0; i < count && result.concat(buffer[i]); i++) {
            }
            break;
        }
    }
    return result;
}
