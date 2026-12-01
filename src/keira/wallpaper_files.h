#pragma once

#include <Arduino.h>

// Home screen wallpaper. A Lua script takes priority over images, the first existing image is used
#define KEIRA_WALLPAPER_LUA_PATH "/sd/wallpaper.lua"
#define KEIRA_WALLPAPER_IMAGE_PATHS \
    { "/sd/wallpaper.gif", "/sd/wallpaper.png", "/sd/wallpaper.jpg", "/sd/wallpaper.jpeg", "/sd/wallpaper.bmp" }

// Makes the file at path (canonical, .lua or an image) the wallpaper: copies it into place and
// removes other wallpaper files, so it's the one the launcher picks. On failure sets err and returns false
bool setWallpaper(const String& path, String& err);
// Removes all wallpaper files, the launcher falls back to its default
bool clearWallpaper();
// Path of the wallpaper the launcher uses now, empty if none
String currentWallpaper();
