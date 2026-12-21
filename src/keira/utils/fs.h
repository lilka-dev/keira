#pragma once

// POSIX filesystem helpers  //////////////////////////////////////////////////////////////////////////
// Keira talks to SD and SPIFFS through plain POSIX calls (fopen, opendir, stat, ...) on canonical VFS
// paths: "/sd/...", "/spiffs/...". Arduino's SD/SPIFFS objects took paths local to a mount point
// ("/..."), so convert them first:
//     lilka::fileutils.getSDRoot() + localPath
//
// Most replacements for the old Arduino calls are one-liners done in place (refactor/fs.yml).
// What is in this file is the part that has no direct POSIX one-liner:
//   - a different return value or side effect (idempotent mkdir, mkdir -p, open + create parents)
//   - needs several calls (listing, entry count, read-to-string, size of an open file)
//   - has no POSIX call at all on this IDF (used/total bytes of a volume)
//
// Including this header also gives you everything the in-place replacements need: <cstdio>,
// <dirent.h>, <sys/stat.h>, <unistd.h>.
//
// Do not add a namespace here, other helpers in keira/utils are global too.
///////////////////////////////////////////////////////////////////////////////////////////////////////

#include <Arduino.h>
#include <lilka.h>
#include <cstdio>
#include <cstdint>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

// True if path is a file or a directory. Mount points ("/sd") count, even though stat() refuses them.
// Replaces SD.exists() / SPIFFS.exists().
bool FsExists(const char* path);

// Creates a directory. Succeeds if the directory is already there, fails if it is a file.
// Replaces SD.mkdir() (plain mkdir() fails with EEXIST on existing directories).
bool FsMakeDir(const char* path);

// Removes a file. Fails if path is not a regular file.
// Replaces SD.remove(). remove() and unlink() are not good enough: FatFs on this IDF deletes empty
// directories with them, and SD.remove() never did.
bool FsRemoveFile(const char* path);

// Removes an empty directory. Fails if path is not a directory.
// Replaces SD.rmdir(). rmdir() is not good enough: FatFs on this IDF implements it as f_unlink(), so
// it deletes a plain file, and SD.rmdir() never did.
bool FsRemoveDir(const char* path);

// Creates a directory and all missing parents, like `mkdir -p`. Succeeds if it already exists.
// Replaces lilka::fileutils.makePath(&SD, ...).
bool FsMakePath(const char* path);

// fopen(), but for a writable mode (anything except "r") also creates the missing parent directories.
// Returns NULL on failure. Replaces SD.open(path, mode, true).
FILE* FsOpenCreate(const char* path, const char* mode);

// Number of entries (files and directories) in a directory, 0 if it can't be read.
// Replaces lilka::fileutils.getEntryCount(&SD, ...).
uint32_t FsEntryCount(const char* path);

// Fills entries with the content of a directory: directories first, then by name.
// The caller owns the array, it must hold at least FsEntryCount() items.
// Returns the number of entries or (size_t)-1 if the directory can't be read, as the SDK did.
// Replaces lilka::fileutils.listDir(&SD, ...).
size_t FsListDir(const char* path, lilka::Entry entries[]);

// Total / used bytes of the volume mounted at mountPoint (LILKA_SD_ROOT or LILKA_SPIFFS_ROOT).
// 0 if it is not mounted. Replaces SD.totalBytes() / SD.usedBytes() / SPIFFS.totalBytes() / SPIFFS.usedBytes().
// POSIX has statvfs() for this, but it is not there on IDF 4.4 (Arduino core 2.0.x), so this goes
// to FatFs and esp_spiffs, exactly where the Arduino wrappers went.
uint64_t FsTotalBytes(const char* mountPoint);
uint64_t FsUsedBytes(const char* mountPoint);

// Size in bytes of an open file, the current position is not touched. 0 if file is NULL.
// Replaces File::size().
size_t FsFileSize(FILE* file);

// Size in bytes of the file called name in the directory dir, 0 if it can't be stat()'ed or is not a file.
// Replaces File::size() of a directory entry: struct dirent has a name, but no size.
size_t FsFileSize(const char* dir, const char* name);

// Everything from the current position to the end of the file. Empty String if file is NULL.
// A String holds up to 64KB (CAPACITY_MAX) so for a bigger file this is the beginning of it.
// Replaces File::readString().
String FsReadString(FILE* file);
