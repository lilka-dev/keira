
#include "keira/app.h"
#include "keira/ksystem.h"

#include <lilka/colors565.h>
#include <lilka/display.h>
#include <lilka/controller.h>
#include "services/watchdog/watchdog.h"
#include <string.h>
#include <errno.h>
#include "keira/utils/string.h"

//=============================================================================
// App Constructors/Destructors
//=============================================================================
App::App(const char* name) {
    if (name) setName(name);
    else setName(APP_NAME);
    setktStackSize(APP_STACK);
    setktPriority(APP_PRIO);
    setktCore(APP_CORE);

    // Set inital drawing flags
    if (!(flags & APP_DRAWING_FLAGS)) {
        setFlags(this->flags | APP_FLAG_DEFAULT);
    }
}
//-----------------------------------------------------------------------------
App::~App() {
    KMTX_LOCK(canvasMutex);

    if (canvas) delete canvas;
    if (backCanvas) delete backCanvas;

    KMTX_UNLOCK(canvasMutex);
}
///////////////////////////////////////////////////////////////////////////////

//=============================================================================
//  App Flags
//=============================================================================
void App::setFlags(AppFlags_t flags) {
    if (this->flags == flags) return;

    this->flags = flags;

    // Keep canvases updated to flags
    initCanvas();
}
//-----------------------------------------------------------------------------
AppFlags_t App::getFlags() {
    return flags;
}
///////////////////////////////////////////////////////////////////////////////

//=============================================================================
// App UI Dialogs:
//=============================================================================
void App::alert(const String& title, const String& description) {
    lilka::Alert alertDialog(title, description);

    alertDialog.addActivationButton(K_BTN_BACK);

    while (!alertDialog.isFinished()) {
        alertDialog.update();
        canvas->fillScreen(lilka::colors::Black);
        alertDialog.draw(canvas);
        queueDraw();
    }
}
//-----------------------------------------------------------------------------
bool App::confirm(const String& title, const String& description) {
    lilka::Alert confirmDialog(title, description);

    confirmDialog.addActivationButton(K_BTN_BACK);
    confirmDialog.addActivationButton(K_BTN_CONFIRM);

    while (!confirmDialog.isFinished()) {
        confirmDialog.update();
        canvas->fillScreen(lilka::colors::Black);
        confirmDialog.draw(canvas);
        queueDraw();
    }

    return confirmDialog.getButton() == K_BTN_CONFIRM;
}
//-----------------------------------------------------------------------------
bool App::errnocheck() {
    if (!errno) return true;

    String errnoStr = StringFormat("errno: %d\n%s", errno, strerror(errno));

    lilka::Alert errnoDialog(K_S_ERROR, errnoStr.c_str());

    errnoDialog.addActivationButton(K_BTN_OK);
    errnoDialog.addActivationButton(K_BTN_BACK);

    while (!errnoDialog.isFinished()) {
        errnoDialog.update();
        canvas->fillScreen(lilka::colors::Black);
        errnoDialog.draw(canvas);
        queueDraw();
    }

    // Reset errno
    errno = 0;

    return false;
}
//-----------------------------------------------------------------------------
String App::input(const String& title, const String& value, bool masked) {
    lilka::InputDialog inputDialog(title);
    inputDialog.setMasked(masked);
    inputDialog.setValue(value);

    while (!inputDialog.isFinished()) {
        inputDialog.update();
        inputDialog.draw(canvas);
        queueDraw();
    }

    return inputDialog.getValue();
}
///////////////////////////////////////////////////////////////////////////////
//========================================================================
//  App UI Misc:
//========================================================================
// Set toolbar contents
void App::setToolBar(const String& toolbar) {
    this->toolBarLabel = toolbar;
}
void App::setToolBarColor(uint16_t color, uint16_t bgcolor) {
    this->toolBarColor = color;
    this->toolBarBgColor = bgcolor;
}
//////////////////////////////////////////////////////////////////////////
//=============================================================================
//  App Canvas management
//=============================================================================
bool App::getRedraw() {
    return redraw; // TODO: atomic?
}
//-----------------------------------------------------------------------------
void App::setRedraw(bool redraw) {
    this->redraw = redraw;
}
//-----------------------------------------------------------------------------
void App::initCanvas() {
    KMTX_LOCK(canvasMutex);

    auto oldCanvas = canvas;
    auto oldBackCanvas = backCanvas;

    // Default canvas shifts
    uint16_t x = 0;
    uint16_t y = KEIRA_STATUSBAR_HEIGHT;

    // Default canvas sizes
    uint16_t w = lilka::display.width();
    uint16_t h = lilka::display.height() - KEIRA_STATUSBAR_HEIGHT;

    // Determine canvas dimensions based on flags
    if (flags & APP_FLAG_FULLSCREEN) {
        x = 0;
        y = 0;
        w = lilka::display.width();
        h = lilka::display.height();
    }

    if (flags & APP_FLAG_STATUSBAR) {
        x = 0;
        y = 0;
        w = lilka::display.width();
        h = KEIRA_STATUSBAR_HEIGHT;
    }

    // Ensure init/reinit needed
    if (canvas && backCanvas) {
        uint16_t cx = canvas->x();
        uint16_t cy = canvas->y();
        uint16_t bx = backCanvas->x();
        uint16_t by = backCanvas->y();

        uint16_t cw = canvas->width();
        uint16_t ch = canvas->height();
        uint16_t bw = backCanvas->width();
        uint16_t bh = backCanvas->height();

        // how to make it less ugly ? :D
        if ((cx == bx) && (cy == by) && (cw == bw) && (ch == bh) && (cy == y) && (cx == x) && (cw == w) && (ch == h)) {
            KMTX_UNLOCK(canvasMutex);
            return;
        }
    }

    // Create canvases
    canvas = new lilka::Canvas(x, y, w, h);
    backCanvas = new lilka::Canvas(x, y, w, h);

    // Fill them with black
    canvas->fillScreen(lilka::colors::Black);
    backCanvas->fillScreen(lilka::colors::Black);

    // Cleanup old canvases if them exist
    if (oldCanvas) delete oldCanvas;
    if (oldBackCanvas) delete oldBackCanvas;

    KMTX_UNLOCK(canvasMutex);
}
//-----------------------------------------------------------------------------
void App::deinitCanvas() {
    KMTX_LOCK(canvasMutex);

    if (canvas) {
        delete canvas;
        canvas = NULL;
    }
    if (backCanvas) {
        delete backCanvas;
        backCanvas = NULL;
    }

    KMTX_UNLOCK(canvasMutex);
}
//-----------------------------------------------------------------------------
void App::queueDraw() {
    // Draw toolbar on top of canvas
    if (toolBarLabel != "") {
        canvas->fillRect(0, canvas->height() - TOOL_BAR_HEIGHT, canvas->width(), TOOL_BAR_HEIGHT, this->toolBarBgColor);

        canvas->setCursor(TOOL_BAR_SAFE_DISTANCE, canvas->height() - 20 / 2); // FONT_Y / 2
        canvas->setFont(FONT_8x13);
        canvas->setTextColor(this->toolBarColor);

        canvas->setTextBound(
            TOOL_BAR_SAFE_DISTANCE, canvas->height() - TOOL_BAR_HEIGHT, TOOL_BAR_WIDTH, TOOL_BAR_HEIGHT
        );

        canvas->printf(this->toolBarLabel.c_str());
    }

    KMTX_LOCK(canvasMutex);

    // Detect if frame was skipped. Need to readjust priorities in this case
    KAPP_DBG if (frame && redraw) {
        skippedFrames++;
        float percentSkipped = skippedFrames * 100 / frame;
        lilka::serial.log("Skipping frame %d. Skipped %f", frame, percentSkipped);
    }

    // Flip canvas
    auto buf = canvas;
    canvas = backCanvas;
    backCanvas = buf;

    // Increment frameCount
    frame++;

    setRedraw(true);

    KMTX_UNLOCK(canvasMutex);

    // Remote launch requested by a service (see AppManager::requestLaunch). We're in our own task and
    // hold no canvas, so spawning here is the same as the user opening an app from this one
    App* launch = ksystem.apps.takeLaunchRequest(this);
    if (launch) {
        ksystem.apps.spawn(launch);
    }

    // Switch to a drawing task
    taskYIELD();
}
