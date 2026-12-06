#include "power.hpp"
#include "ui_drawing.hpp"
#include <OperatingModes.h>
#ifdef OLED_128x64

extern uint8_t buttonAF[sizeof(buttonA)];
extern uint8_t buttonBF[sizeof(buttonB)];
extern uint8_t disconnectedTipF[sizeof(disconnectedTip)];

void ui_draw_homescreen_detailed(TemperatureType_t tipTemp) {
  if (isTipDisconnected()) {
    if (OLED::getRotation()) {
      // in right handed mode we want to draw over the first part
      OLED::drawArea(56, 16, 56, 32, disconnectedTipF);
    } else {
      OLED::drawArea(0, 16, 56, 32, disconnectedTip);
    }
    if (OLED::getRotation()) {
      OLED::setCursor(10, 24);
    } else {
      OLED::setCursor(62, 24);
    }
    uint32_t Vlt = getInputVoltageX10(getSettingValue(SettingsOptions::VoltageDiv), 0);
    OLED::printNumber(Vlt / 10, 2, FontStyle::SMALL);
    OLED::print(SmallSymbolDot, FontStyle::SMALL);
    OLED::printNumber(Vlt % 10, 1, FontStyle::SMALL);
    OLED::print(SmallSymbolVolts, FontStyle::SMALL);
    OLED::setCursor(115, 16);
    ui_draw_power_source_icon();
  } else {
    const uint8_t statusW = 5 * 8;              // "NN.NW" / "NN.NV" are 5 cells in the 8x16 small font
    const uint8_t tempW   = (3 * 16) + (2 * 8); // 3 large digits + small "°C"
    const int16_t statusX = OLED_MAX_X - statusW;

    // Set temperature
    OLED::setCursor(6, 1);
    OLED::printNumber(getSettingValue(SettingsOptions::SolderingTemp), 3, FontStyle::SMALL);
    OLED::printSymbolDeg(FontStyle::SMALL);

    if (!(getSettingValue(SettingsOptions::CoolingTempBlink) && (tipTemp > 55) && (xTaskGetTickCount() % 1000 < 300))) {
      // Blink temp if setting enable and temp < 55° (OFF 300ms / ON 700ms)
      OLED::setCursor(6, 16);
      ui_draw_tip_temperature(false, FontStyle::XLARGE);
      OLED::setCursor(OLED::getCursorX(), OLED::getCursorY() + 3);
      OLED::printSymbolDeg(FontStyle::SMALL);
    }

    // Power bar
    ui_draw_power_bar(6, 52, tempW, 8);

    // Vertical divider
    OLED::drawFilledRect(statusX - 8, 2, statusX - 8, 60, false);

    // Power source
    OLED::setCursor(statusX, 1);
    printPowerSource();

    // Power source icon
    OLED::setCursor(114, 0);
    ui_draw_power_source_icon(true);

    // Input voltage
    OLED::setCursor(statusX, 17);
    printVoltage();
    OLED::print(SmallSymbolVolts, FontStyle::SMALL);

    // Wattage
    OLED::setCursor(statusX, 33);
    uint32_t x10Watt = x10WattHistory.average();
    printWattage(x10Watt, FontStyle::SMALL);

    // Handle type
    OLED::setCursor(statusX + 8, 49);
    printHandleType();
  }
}
#endif