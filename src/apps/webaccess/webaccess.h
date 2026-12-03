#pragma once

#include "keira/app.h"
#include "services/web/web.h"

// Pairs browsers with the web API: shows the device address and a QR code for the catalog,
// takes the button combo a browser shows, and manages paired browsers.
class WebAccessApp : public App {
public:
    WebAccessApp();

private:
    void run() override;
    void draw();
    void drawKey(int16_t x, int16_t y, uint8_t button, bool filled);
    void showClients();
    void flash(const String& text, uint16_t color);
    static bool readComboButton(const lilka::State& state, uint8_t& button);

    WebService* web = NULL;
    NetworkService* network = NULL;
    uint8_t entered[PAIR_COMBO_LEN] = {0};
    uint8_t enteredCount = 0;
    String message;
    uint16_t messageColor = 0;
    uint32_t messageUntil = 0;
};
