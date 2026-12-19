#include "vfs.h"

KeiraVFS::KeiraVFS(const char* path) {
    strcpy(this->mountPoint, path);
}

// Returns current offset in a directory stream
// @param pdir pointer to directory stream
// @returns offset
long KeiraVFS::telldir(kvfs_dir_t* pdir) {
    KVFS_DBG lilka::serial.log("[KVFS] %s offset %d\n", __PRETTY_FUNCTION__, pdir->offset);
    return pdir->offset;
}

// Sets current directory stream offset. Note offset should be a number
// once provided by telldir only, cause doesn't always meant to be an
// index
// @param pdir pointer to directory stream
void KeiraVFS::seekdir(kvfs_dir_t* pdir, long offset) {
    KVFS_DBG lilka::serial.log("[KVFS] %s to new offset:%d\n", __PRETTY_FUNCTION__, offset);
    pdir->offset = offset;
}

void KeiraVFS::mount() {
    esp_vfs_t v = {};

    // Use the context-pointer (_p) versions
    v.flags = ESP_VFS_FLAG_CONTEXT_PTR;
    // TODO: ESP_VFS_FLAG_READONLY_FS

    // our vtable exactly fits the esp_vfs_t description, so we use this
    // elegant way and just copy it in esp_vfs_t without mindfuck with a c++ness
    // this makes wrapper makings for almost anything in esp_idf incredibly simple
    // and incredibly fast as well
    void** vtable = *reinterpret_cast<void***>(this);
    void** vfs_table = reinterpret_cast<void**>((reinterpret_cast<uintptr_t>(&v) + sizeof(v.flags)));
    memcpy(vfs_table, vtable, sizeof(esp_vfs_t) - sizeof(v.flags));

    // mount
    if (this->mounted) return;
    esp_err_t err = esp_vfs_register(mountPoint, &v, this);
    if (err != ESP_OK) {
        lilka::serial.err("Failed to mount VFS \"%s\": %s", mountPoint, esp_err_to_name(err));
        return;
    }
    this->mounted = true;
}

void KeiraVFS::umount() {
    if (this->mounted) esp_vfs_unregister(mountPoint);
    this->mounted = false;
}

const char* KeiraVFS::getMountPoint() {
    return mountPoint;
}