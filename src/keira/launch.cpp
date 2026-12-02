#include "keira/launch.h"

#include "keira/keira.h"
#include "apps/fmanager/fmanager.h"

App* createAppForPath(const String& path) {
    // FMEntry keeps names in fixed buffers
    if (path.length() >= MAX_PATH) return NULL;

    FMEntry entry = FileManagerApp::pathToEntry(path);
    switch (entry.type) {
        case FT_NES_ROM:
            return new NesApp(path);
        case FT_BIN:
            return new MultiBootApp(path);
        case FT_LUA_SCRIPT:
            return new LuaFileRunnerApp(path);
        case FT_SOUND:
            return new MadPlayerApp(path);
        case FT_LT:
            return new LilTrackerApp(path);
        case FT_IMAGE:
            return new ImageViewerApp(path);
        default:
            return NULL;
    }
}
