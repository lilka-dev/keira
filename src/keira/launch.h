#pragma once

#include <Arduino.h>

class App;

// Creates the app that opens given file, the same one the file manager would use (see K_FT_*_HANDLER).
// path must be canonical (/sd/..., /spiffs/...). Returns NULL for folders and unsupported files.
// The app isn't spawned: pass it to AppManager::spawn() from an app task, or to requestLaunch() otherwise
App* createAppForPath(const String& path);
