#include "power.hpp"
#include "ui_drawing.hpp"
#ifdef OLED_128x64

void ui_draw_soldering_basic_status(bool boost_mode_on) {
  (void)boost_mode_on;
  const uint8_t tempW = (3 * 16) + (2 * 8); // 3 large digits + small "°C"
  const int16_t tempX = (OLED_MAX_X - tempW) / 2 + 4;

  // Handle type
  OLED::setCursor(OLED_MAX_X - 32, 0);
  printHandleType();

  // Draw heat symbol
  ui_draw_heat_status(1, 21, boost_mode_on);

  // Tip temperature
  OLED::setCursor(tempX, 16);
  ui_draw_tip_temperature(false, FontStyle::XLARGE);
  OLED::setCursor(OLED::getCursorX(), OLED::getCursorY() + 3);
  OLED::printSymbolDeg(FontStyle::SMALL);

  // Power source icon
  OLED::setCursor(115, 16);
  ui_draw_power_source_icon();
}

#endif