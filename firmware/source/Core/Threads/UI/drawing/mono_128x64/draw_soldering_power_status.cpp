#include "power.hpp"
#include "ui_drawing.hpp"
#include <OperatingModes.h>
#ifdef OLED_128x64

#ifdef PID_DEBUG
extern volatile int32_t PIDDebugResults[3];

void printPIDTerm(int32_t x10Watt, FontStyle style) {
  if (x10Watt < 0) {
    // Print minus for negative numbers and invert to positive
    OLED::print(SmallSymbolMinus, style);
    x10Watt = -x10Watt;
  } else {
    OLED::print(SmallSymbolSpace, style);
  }

  if (x10Watt > 9999) {
    x10Watt = 9999; // Clamp
  }

  printWattage(x10Watt, style);
}
#endif

void ui_draw_soldering_power_status(bool boost_mode_on) {
#ifdef PID_DEBUG
  OLED::setCursor(8, 0);
  ui_draw_tip_temperature(true, FontStyle::SMALL);
  // OLED::setCursor(0, 0);
  // uint32_t x10Watt = x10WattHistory.average();
  // printWattage(x10Watt, FontStyle::SMALL);
  OLED::setCursor(80, 0);
  printPIDTerm(PIDDebugResults[0], FontStyle::SMALL);
  OLED::setCursor(0, 16);
  printPIDTerm(PIDDebugResults[1], FontStyle::SMALL);
  OLED::setCursor(80, 16);
  printPIDTerm(PIDDebugResults[2], FontStyle::SMALL);
#else
  (void)boost_mode_on;
  const uint8_t statusW = 5 * 8;              // "NN.NW" / "NN.NV" are 5 cells in the 8x16 small font
  const uint8_t tempW   = (3 * 16) + (2 * 8); // 3 large digits + small "°C"
  const int16_t statusX = OLED_MAX_X - statusW;

  // Set temperature
  OLED::setCursor(6, 1);
  if (boost_mode_on) {
    if (xTaskGetTickCount() % 1000 > 300) {
      // Blink temp if boost is active (OFF 300ms / ON 700ms)
      OLED::printNumber(getSettingValue(SettingsOptions::BoostTemp), 3, FontStyle::SMALL);
      OLED::printSymbolDeg(FontStyle::SMALL);
    }
  } else {
    OLED::printNumber(getSettingValue(SettingsOptions::SolderingTemp), 3, FontStyle::SMALL);
    OLED::printSymbolDeg(FontStyle::SMALL);
  }

  // Heat symbol
  OLED::setCursor(6 + tempW - 14, 0);
  OLED::drawSymbol(14);

  // Tip temperature
  OLED::setCursor(6, 16);
  ui_draw_tip_temperature(false, FontStyle::XLARGE);
  OLED::setCursor(OLED::getCursorX(), OLED::getCursorY() + 3);
  OLED::printSymbolDeg(FontStyle::SMALL);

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
#endif
}
#endif
