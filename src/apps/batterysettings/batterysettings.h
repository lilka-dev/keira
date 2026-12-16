#pragma once

#include <lilka.h>
#include "keira/app.h"
#include "keira/keira.h"

class BatterySettingsApp : public App {
public:
    BatterySettingsApp();

private:
    lilka::Menu menu;

    void run() override;
    void onBatteryInfo();
    void onTopResistor();
    void onBottomResistor();
    void onMinVoltage();
    void onMaxVoltage();
    void onMenuBack();
    void setDividerResistor(bool isTop, int16_t itemIndex, const char* title);
    void setVoltageLimit(bool isMin, int16_t itemIndex, const char* title);
};
