#include "lualilka_fs.h"
#include "lilka.h"
#include "keira/keira.h"
#include <errno.h>
#include <limits.h>
#include <sys/stat.h>

// Read in chunks so a large count only costs memory for data that is actually there
#define LUALILKA_FS_READ_CHUNK 4096

String luapath_to_path(lua_State* L, const char* path) {
    // Empty path
    if (strlen(path) == 0) return "/";

    // Absolute path
    if (path[0] == '/') return String(path);

    // Relative path
    lua_getfield(L, LUA_REGISTRYINDEX, "dir");
    const char* dir = lua_tostring(L, -1);
    lua_pop(L, 1);

    return String(dir) + "/" + path;
}

// Resolve argument `arg` to an absolute path kept on the Lua stack.
// No C++ object outlives this call, so callers can raise Lua errors without leaking.
static const char* lualilka_fs_check_path(lua_State* L, int arg) {
    const char* path = luaL_checkstring(L, arg);
    {
        String resolved = luapath_to_path(L, path);
        lua_pushstring(L, resolved.c_str());
    }
    return lua_tostring(L, -1);
}

// File handle of method `self`, or a Lua error if it failed to open or was closed
static FILE* lualilka_fs_check_open_file(lua_State* L) {
    FILE* file = *reinterpret_cast<FILE**>(luaL_checkudata(L, 1, FILE_OBJECT));
    if (!file) {
        luaL_error(L, K_S_LUA_FS_NOT_OPEN_ERROR);
    }
    return file;
}

static int lualilka_fs_create_object_file(lua_State* L) {
    // Read the optional mode before lualilka_fs_check_path() pushes onto the stack
    const char* mode = luaL_optstring(L, 2, "r");
    const char* path = lualilka_fs_check_path(L, 1);
    *reinterpret_cast<FILE**>(lua_newuserdata(L, sizeof(FILE*))) = fopen(path, mode);
    luaL_setmetatable(L, FILE_OBJECT);
    return 1;
}

// file:close(), also __gc and __close. Safe to call more than once.
static int lualilka_fs_file_close(lua_State* L) {
    FILE** file = reinterpret_cast<FILE**>(luaL_checkudata(L, 1, FILE_OBJECT));
    if (*file) {
        fclose(*file);
        *file = nullptr;
    }
    return 0;
}

static int lualilka_fs_file_size(lua_State* L) {
    FILE* file = lualilka_fs_check_open_file(L);

    // TODO: use fsize() from pr#120
    long initial_offset = ftell(file);
    if (initial_offset < 0 || fseek(file, 0, SEEK_END) != 0) {
        return luaL_error(L, K_S_LUA_FS_SIZE_READ_ERROR);
    }
    long size = ftell(file);
    fseek(file, initial_offset, SEEK_SET);
    if (size < 0) {
        return luaL_error(L, K_S_LUA_FS_SIZE_READ_ERROR);
    }

    lua_pushinteger(L, size);
    return 1;
}

static int lualilka_fs_file_seek(lua_State* L) {
    FILE* file = lualilka_fs_check_open_file(L);
    lua_Number pos = luaL_checknumber(L, 2);
    luaL_argcheck(L, pos >= 0 && pos <= LONG_MAX, 2, K_S_LUA_FS_NEGATIVE_ARG);

    if (fseek(file, static_cast<long>(pos), SEEK_SET) != 0) {
        return luaL_error(L, K_S_LUA_FS_SEEK_ERROR);
    }
    return 0;
}

static int lualilka_fs_file_read(lua_State* L) {
    FILE* file = lualilka_fs_check_open_file(L);
    lua_Number count = luaL_checknumber(L, 2);
    luaL_argcheck(L, count >= 0, 2, K_S_LUA_FS_NEGATIVE_ARG);
    size_t remaining = count >= static_cast<lua_Number>(SIZE_MAX) ? SIZE_MAX : static_cast<size_t>(count);

    luaL_Buffer buffer;
    luaL_buffinit(L, &buffer);
    while (remaining > 0) {
        size_t chunk = remaining < LUALILKA_FS_READ_CHUNK ? remaining : LUALILKA_FS_READ_CHUNK;
        char* dest = luaL_prepbuffsize(&buffer, chunk);
        size_t bytesRead = fread(dest, 1, chunk, file);
        luaL_addsize(&buffer, bytesRead);
        remaining -= bytesRead;
        if (bytesRead < chunk) break;
    }

    if (ferror(file)) {
        clearerr(file);
        return luaL_error(L, K_S_LUA_FS_READ_FILE_ERROR);
    }

    luaL_pushresult(&buffer);
    return 1;
}

// true while the file is open: fs.open() failed or file:close() was called otherwise
static int lualilka_fs_file_exists(lua_State* L) {
    const FILE* file = *reinterpret_cast<FILE**>(luaL_checkudata(L, 1, FILE_OBJECT));
    lua_pushboolean(L, file != nullptr);
    return 1;
}

static int lualilka_fs_file_write(lua_State* L) {
    FILE* file = lualilka_fs_check_open_file(L);
    size_t length;
    const char* data = luaL_checklstring(L, 2, &length);

    // fwrite, not fprintf("%s"): strings may contain '\0'
    if (fwrite(data, 1, length, file) != length) {
        return luaL_error(L, K_S_LUA_FS_WRITE_ERROR);
    }
    return 0;
}

int lualilka_fs_list_dir(lua_State* L) {
    int n = lua_gettop(L);

    if (n != 1) {
        return luaL_error(L, K_S_LUA_FS_ARGS_1_FMT, n);
    }

    const char* path = lualilka_fs_check_path(L, 1);

    DIR* dir = opendir(path);
    if (!dir) {
        return luaL_error(L, K_S_LUA_FS_DIR_READ_ERROR_FMT, path, strerror(errno));
    }

    lua_newtable(L);

    const struct dirent* dir_entry = NULL;

    lua_Integer index = 1; /* In lua indices start at 1 */
    while ((dir_entry = readdir(dir)) != NULL) {
        lua_pushstring(L, dir_entry->d_name);
        lua_rawseti(L, -2, index);
        index++;
    }

    closedir(dir);

    return 1;
}

int lualilka_fs_remove(lua_State* L) {
    int n = lua_gettop(L);

    if (n != 1) {
        return luaL_error(L, K_S_LUA_FS_ARGS_1_FMT, n);
    }

    const char* path = lualilka_fs_check_path(L, 1);

    if (remove(path) != 0) {
        return luaL_error(L, K_S_LUA_FS_REMOVE_ERROR_FMT, path, strerror(errno));
    }

    return 0;
}

int lualilka_fs_rename(lua_State* L) {
    int n = lua_gettop(L);

    if (n != 2) {
        return luaL_error(L, K_S_LUA_FS_ARGS_2_FMT, n);
    }

    const char* old_name = lualilka_fs_check_path(L, 1);
    const char* new_name = lualilka_fs_check_path(L, 2);

    if (rename(old_name, new_name) != 0) {
        return luaL_error(L, K_S_LUA_FS_RENAME_ERROR_FMT, old_name, new_name, strerror(errno));
    }

    return 0;
}

int lualilka_fs_join_path(lua_State* L) {
    int n = lua_gettop(L);

    if (n != 2) {
        return luaL_error(L, K_S_LUA_FS_ARGS_2_FMT, n);
    }

    const char* lpath = luaL_checkstring(L, 1);
    const char* rpath = luaL_checkstring(L, 2);

    lua_pushstring(L, lilka::fileutils.joinPath(lpath, rpath).c_str());

    return 1;
}

// fs.mkpath(path): create a directory and any missing parents (like mkdir -p)
int lualilka_fs_mk_path(lua_State* L) {
    if (lua_gettop(L) != 1) {
        return luaL_error(L, K_S_LUA_FS_ARGS_1_FMT, lua_gettop(L));
    }
    const char* path = lualilka_fs_check_path(L, 1);

    if (strlen(path) > PATH_MAX) {
        return luaL_error(L, K_S_LUA_FS_MKDIR_ERROR_FMT, path, strerror(ENAMETOOLONG));
    }

    // Copy with repeated slashes collapsed and trailing slashes dropped: "/sd//a/b/" -> "/sd/a/b"
    char buf[PATH_MAX + 1];
    size_t len = 0;
    for (const char* c = path; *c; c++) {
        if (*c == '/' && len > 0 && buf[len - 1] == '/') continue;
        buf[len++] = *c;
    }
    while (len > 1 && buf[len - 1] == '/')
        len--;
    buf[len] = '\0';

    // Skip root "/<mount>"
    const char* p = strchr(buf + 1, '/');
    if (!p) return 0;

    for (;;) {
        char* sep = strchr(p + 1, '/');
        if (sep) *sep = '\0';

        if (mkdir(buf, 0777) != 0) {
            int err = errno;
            struct stat st;
            // An existing directory is fine, an existing file is not
            if (err != EEXIST || stat(buf, &st) != 0 || !S_ISDIR(st.st_mode)) {
                return luaL_error(L, K_S_LUA_FS_MKDIR_ERROR_FMT, buf, strerror(err == EEXIST ? ENOTDIR : err));
            }
        }

        if (!sep) break;

        *sep = '/';
        p = sep;
    }

    return 0;
}

static const luaL_Reg lualilka_fs[] = {
    {"ls", lualilka_fs_list_dir},
    {"remove", lualilka_fs_remove},
    {"rename", lualilka_fs_rename},
    {"open", lualilka_fs_create_object_file},
    {"joinpath", lualilka_fs_join_path},
    {"mkpath", lualilka_fs_mk_path},
    {NULL, NULL},
};

int lualilka_fs_register(lua_State* L) {
    luaL_newlib(L, lualilka_fs);
    lua_setglobal(L, "fs");

    // Shared with sdcard.open(): lualilka_sdcard_register() runs first, these methods replace its ones
    luaL_newmetatable(L, FILE_OBJECT);
    lua_pushcfunction(L, lualilka_fs_file_close);
    lua_setfield(L, -2, "__gc");
    lua_pushcfunction(L, lualilka_fs_file_close);
    lua_setfield(L, -2, "__close");
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, "__index");

    lua_pushcfunction(L, lualilka_fs_file_size);
    lua_setfield(L, -2, "size");
    lua_pushcfunction(L, lualilka_fs_file_seek);
    lua_setfield(L, -2, "seek");
    lua_pushcfunction(L, lualilka_fs_file_read);
    lua_setfield(L, -2, "read");
    lua_pushcfunction(L, lualilka_fs_file_write);
    lua_setfield(L, -2, "write");
    lua_pushcfunction(L, lualilka_fs_file_exists);
    lua_setfield(L, -2, "exists");
    lua_pushcfunction(L, lualilka_fs_file_close);
    lua_setfield(L, -2, "close");

    lua_pop(L, 1);

    return 0;
}
