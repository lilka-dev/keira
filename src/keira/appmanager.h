#pragma once
// Libraries
#include <Arduino.h>
#include <lilka.h>

// System components
#include "keira/mutex.h"
#include "keira/bits/appmanager.h"
#include "keira/threadmanager.h"
#include "keira/app.h"

// Uncomment to get debug information
// #define KEIRA_APPMANAGER_DEBUG

typedef struct {
    String message;
    uint64_t startTime;
    uint64_t endTime;
    SemaphoreHandle_t mtx;
} KeiraToast;

class AppManager : public ThreadManager {
public:
    AppManager();
    void run() override;

    // Setups/Retrives currently set panel displayed on a top of the screen
    KMTX_SETER_GETER(App*, panel, panelMtx);
    // Spawns new app
    void spawn(App* app, bool autoSuspend = true);
    // Renders screen to given canvas
    void renderToCanvas(lilka::Canvas* canvas);
    // Starts toast
    void startToast(String message, uint64_t duration = 2500);

    // Remote launch, for tasks that aren't apps (e.g. web API).
    // spawn() is safe only from the top app's own task, so the app waits in a single slot until the
    // top app takes it on its next queueDraw() and spawns it the usual way.
    // Takes ownership of app. Returns launch id, or 0 if another launch is still pending (app is deleted)
    uint32_t requestLaunch(App* app);
    // True while launch with given id still waits in the slot
    bool isLaunchPending(uint32_t id);
    // Removes launch with given id from the slot and deletes its app. False if it was already taken
    bool cancelLaunch(uint32_t id);
    // Called by App::queueDraw(). Returns pending app if caller is the top app, NULL otherwise
    App* takeLaunchRequest(const App* caller);
    // Name of the top app, empty if there is none
    String getTopAppName();

private:
    // Performs app runing
    void threadsRun() override;

    // Performs toast rendering to given canvas
    void renderToast(lilka::Canvas* canvas);
    // Storage for toast
    KeiraToast toast = KEIRA_TOAST_INITIALIZER;
    // TopPanel (StatusBarApp)
    App* panel = NULL;
    SemaphoreHandle_t panelMtx = xSemaphoreCreateMutex();
    // Used for capping framerate to A
    TickType_t lastFrameTick = xTaskGetTickCount();
    // Remote launch slot
    App* pendingLaunch = NULL;
    uint32_t pendingLaunchId = 0;
    uint32_t lastLaunchId = 0;
    SemaphoreHandle_t launchMtx = xSemaphoreCreateMutex();
};
