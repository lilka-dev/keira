#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdlib>

#include "keira/keira.h"
#include "keira/utils/string.h"
#include "batterysettings.h"

namespace {

bool parsePositiveNumber(const String& rawInput, double& outVal, String& outSuffix) {
    String s = rawInput;
    s.trim();
    if (s.isEmpty()) {
        return false;
    }

    const char* str = s.c_str();
    size_t idx = 0;
    bool hasDigit = false;
    bool hasDot = false;

    while (str[idx] != '\0') {
        unsigned char c = static_cast<unsigned char>(str[idx]);
        if (std::isdigit(c)) {
            hasDigit = true;
            idx++;
        } else if (c == '.' && !hasDot) {
            hasDot = true;
            idx++;
        } else {
            break;
        }
    }

    if (!hasDigit) {
        return false;
    }

    outVal = std::strtod(s.substring(0, idx).c_str(), nullptr);
    if (outVal <= 0.0) {
        return false;
    }

    outSuffix = s.substring(idx);
    outSuffix.trim();
    outSuffix.toLowerCase();
    return true;
}

/// Parse a resistor value string (e.g. "33", "10K", "10 K", "1M", "10к") into kOhm.
bool parseResistorKOhm(const String& rawInput, uint32_t& outKOhm) {
    double baseVal = 0.0;
    String suffix;
    if (!parsePositiveNumber(rawInput, baseVal, suffix)) {
        return false;
    }

    double multiplier = 1.0;
    if (suffix.isEmpty() || suffix == "k" || suffix == "к" || suffix == "К") {
        multiplier = 1.0;
    } else if (suffix == "m" || suffix == "м" || suffix == "М") {
        multiplier = 1000.0;
    } else if (suffix == "r" || suffix == "р" || suffix == "Р") {
        multiplier = 0.001;
    } else {
        return false;
    }

    double kOhm = std::round(baseVal * multiplier);
    if (kOhm < 1.0 || kOhm > static_cast<double>(UINT32_MAX)) {
        return false;
    }

    outKOhm = static_cast<uint32_t>(kOhm);
    return true;
}

/// Parse a voltage string (e.g. "3.2", "3.2V", "3200mV") into Volts.
bool parseVoltageVolts(const String& rawInput, float& outVolts) {
    double baseVal = 0.0;
    String suffix;
    if (!parsePositiveNumber(rawInput, baseVal, suffix)) {
        return false;
    }

    double multiplier = 1.0;
    if (suffix.isEmpty() || suffix == "v" || suffix == "в" || suffix == "В") {
        multiplier = 1.0;
    } else if (suffix == "mv" || suffix == "мв" || suffix == "мВ" || suffix == "МВ" || suffix == "Мв") {
        multiplier = 0.001;
    } else {
        return false;
    }

    double volts = baseVal * multiplier;
    if (volts <= 0.0 || volts > 5.0) {
        return false;
    }

    outVolts = static_cast<float>(volts);
    return true;
}

} // namespace

BatterySettingsApp::BatterySettingsApp() : App("BatterySettings") {
    menu.setTitle(K_S_LAUNCHER_BATTERY);
    menu.addItem(
        K_S_LAUNCHER_BATTERY_INFO,
        0,
        lilka::colors::White,
        "",
        LILKA_MENU_CLBK_CAST(&BatterySettingsApp::onBatteryInfo),
        LILKA_MENU_CLBK_DATA_CAST(this)
    );
    menu.addItem(
        K_S_LAUNCHER_BATTERY_R_TOP,
        0,
        lilka::colors::White,
        String(lilka::battery.getTopResistor()),
        LILKA_MENU_CLBK_CAST(&BatterySettingsApp::onTopResistor),
        LILKA_MENU_CLBK_DATA_CAST(this)
    );
    menu.addItem(
        K_S_LAUNCHER_BATTERY_R_BOTTOM,
        0,
        lilka::colors::White,
        String(lilka::battery.getBottomResistor()),
        LILKA_MENU_CLBK_CAST(&BatterySettingsApp::onBottomResistor),
        LILKA_MENU_CLBK_DATA_CAST(this)
    );
    menu.addItem(
        K_S_LAUNCHER_BATTERY_MIN_VOLTAGE,
        0,
        lilka::colors::White,
        String(lilka::battery.getEmptyVoltage(), 2) + "V",
        LILKA_MENU_CLBK_CAST(&BatterySettingsApp::onMinVoltage),
        LILKA_MENU_CLBK_DATA_CAST(this)
    );
    menu.addItem(
        K_S_LAUNCHER_BATTERY_MAX_VOLTAGE,
        0,
        lilka::colors::White,
        String(lilka::battery.getFullVoltage(), 2) + "V",
        LILKA_MENU_CLBK_CAST(&BatterySettingsApp::onMaxVoltage),
        LILKA_MENU_CLBK_DATA_CAST(this)
    );
    menu.addItem(
        K_S_MENU_BACK,
        0,
        lilka::colors::White,
        "",
        LILKA_MENU_CLBK_CAST(&BatterySettingsApp::onMenuBack),
        LILKA_MENU_CLBK_DATA_CAST(this)
    );
    menu.addActivationButton(K_BTN_BACK);
}

void BatterySettingsApp::onBatteryInfo() {
    if (menu.getButton() == K_BTN_BACK) {
        return;
    }
    menu.isFinished();

    lilka::BatteryStatus status = lilka::battery.getStatus();
    const char* statusStr = K_S_LAUNCHER_BATTERY_STATUS_NOT_PRESENT;
    switch (status) {
        case lilka::BATTERY_STATUS_DISCHARGING:
            statusStr = K_S_LAUNCHER_BATTERY_STATUS_DISCHARGING;
            break;
        case lilka::BATTERY_STATUS_CHARGING:
            statusStr = K_S_LAUNCHER_BATTERY_STATUS_CHARGING;
            break;
        case lilka::BATTERY_STATUS_FULL:
            statusStr = K_S_LAUNCHER_BATTERY_STATUS_FULL;
            break;
        case lilka::BATTERY_STATUS_NOT_PRESENT:
        default:
            statusStr = K_S_LAUNCHER_BATTERY_STATUS_NOT_PRESENT;
            break;
    }

    int level = lilka::battery.readLevel();
    String levelStr = level >= 0 ? String(level) + "%" : "N/A";

    uint32_t voltageMv = lilka::battery.readVoltage();
    String voltageStr = voltageMv > 0 ? StringFormat("%.2f V (%u mV)", voltageMv / 1000.0f, voltageMv) : "N/A";

    alert(
        K_S_LAUNCHER_BATTERY_INFO,
        StringFormat(K_S_LAUNCHER_BATTERY_INFO_FMT, statusStr, levelStr.c_str(), voltageStr.c_str())
    );
}

void BatterySettingsApp::onTopResistor() {
    if (menu.getButton() == K_BTN_BACK) {
        return;
    }
    menu.isFinished();
    setDividerResistor(true, 1, K_S_LAUNCHER_BATTERY_R_TOP);
}

void BatterySettingsApp::onBottomResistor() {
    if (menu.getButton() == K_BTN_BACK) {
        return;
    }
    menu.isFinished();
    setDividerResistor(false, 2, K_S_LAUNCHER_BATTERY_R_BOTTOM);
}

void BatterySettingsApp::onMinVoltage() {
    if (menu.getButton() == K_BTN_BACK) {
        return;
    }
    menu.isFinished();
    setVoltageLimit(true, 3, K_S_LAUNCHER_BATTERY_MIN_VOLTAGE);
}

void BatterySettingsApp::onMaxVoltage() {
    if (menu.getButton() == K_BTN_BACK) {
        return;
    }
    menu.isFinished();
    setVoltageLimit(false, 4, K_S_LAUNCHER_BATTERY_MAX_VOLTAGE);
}

void BatterySettingsApp::onMenuBack() {
}

void BatterySettingsApp::setDividerResistor(bool isTop, int16_t itemIndex, const char* title) {
    uint32_t currentVal = isTop ? lilka::battery.getTopResistor() : lilka::battery.getBottomResistor();
    const char* prompt = isTop ? K_S_LAUNCHER_BATTERY_ENTER_R_TOP : K_S_LAUNCHER_BATTERY_ENTER_R_BOTTOM;

    String userInput = input(prompt, String(currentVal));
    userInput.trim();
    if (userInput.isEmpty()) {
        return;
    }

    uint32_t newVal = 0;
    if (!parseResistorKOhm(userInput, newVal)) {
        alert(K_S_ERROR, K_S_LAUNCHER_BATTERY_INVALID_RESISTOR);
        return;
    }

    if (newVal == currentVal) {
        return;
    }

    if (!confirm(title, StringFormat(K_S_LAUNCHER_BATTERY_CONFIRM_RESISTOR_FMT, newVal))) {
        return;
    }

    NVS_LOCK;
    if (isTop) {
        lilka::battery.setTopResistor(newVal);
        menu.setItem(itemIndex, title, nullptr, lilka::colors::White, String(lilka::battery.getTopResistor()));
    } else {
        lilka::battery.setBottomResistor(newVal);
        menu.setItem(itemIndex, title, nullptr, lilka::colors::White, String(lilka::battery.getBottomResistor()));
    }
    NVS_UNLOCK;
}

void BatterySettingsApp::setVoltageLimit(bool isMin, int16_t itemIndex, const char* title) {
    float currentVal = isMin ? lilka::battery.getEmptyVoltage() : lilka::battery.getFullVoltage();
    float otherVal = isMin ? lilka::battery.getFullVoltage() : lilka::battery.getEmptyVoltage();
    const char* prompt = isMin ? K_S_LAUNCHER_BATTERY_ENTER_MIN_VOLTAGE : K_S_LAUNCHER_BATTERY_ENTER_MAX_VOLTAGE;

    String userInput = input(prompt, String(currentVal, 2));
    userInput.trim();
    if (userInput.isEmpty()) {
        return;
    }

    float newVal = 0.0f;
    if (!parseVoltageVolts(userInput, newVal)) {
        alert(K_S_ERROR, K_S_LAUNCHER_BATTERY_INVALID_VOLTAGE);
        return;
    }

    if ((isMin && newVal >= otherVal) || (!isMin && newVal <= otherVal)) {
        alert(K_S_ERROR, K_S_LAUNCHER_BATTERY_INVALID_VOLTAGE);
        return;
    }

    if (std::fabs(newVal - currentVal) < 0.001f) {
        return;
    }

    if (!confirm(title, StringFormat(K_S_LAUNCHER_BATTERY_CONFIRM_VOLTAGE_FMT, newVal))) {
        return;
    }

    NVS_LOCK;
    if (isMin) {
        lilka::battery.setEmptyVoltage(newVal);
        menu.setItem(
            itemIndex, title, nullptr, lilka::colors::White, String(lilka::battery.getEmptyVoltage(), 2) + "V"
        );
    } else {
        lilka::battery.setFullVoltage(newVal);
        menu.setItem(itemIndex, title, nullptr, lilka::colors::White, String(lilka::battery.getFullVoltage(), 2) + "V");
    }
    NVS_UNLOCK;
}

void BatterySettingsApp::run() {
    while (!menu.isFinished()) {
        menu.update();
        menu.draw(canvas);
        queueDraw();
    }
}
