#include "ui_drawing.hpp"

#ifdef OLED_128x64

extern uint8_t buttonAF[sizeof(buttonA)];
extern uint8_t buttonBF[sizeof(buttonB)];
extern uint8_t disconnectedTipF[sizeof(disconnectedTip)];

void ui_draw_homescreen_simplified(TemperatureType_t tipTemp) {
  bool tempOnDisplay          = false;
  bool tipDisconnectedDisplay = false;
  if (OLED::getRotation()) {
    OLED::drawArea(58, 16, 56, 32, buttonAF);
    OLED::drawArea(0, 16, 56, 32, buttonBF);
  } else {
    OLED::drawArea(0, 16, 56, 32, buttonA);  // Needs to be flipped so button ends up
    OLED::drawArea(58, 16, 56, 32, buttonB); // on right side of screen
  }
  OLED::setCursor(115, 16);
  ui_draw_power_source_icon();
  tipDisconnectedDisplay = false;
  if (tipTemp > 55) {
    tempOnDisplay = true;
  } else if (tipTemp < 45) {
    tempOnDisplay = false;
  }
  if (isTipDisconnected()) {
    tempOnDisplay          = false;
    tipDisconnectedDisplay = true;
  }
  if (tempOnDisplay || tipDisconnectedDisplay) {
    // draw temp over the start soldering button
    // Location changes on screen rotation
    if (OLED::getRotation()) {
      // in right handed mode we want to draw over the first part
      OLED::fillArea(58, 16, 56, 32, 0); // clear the area for the temp
      OLED::setCursor(58, 20);           // y=20 centres the 24px temp; x=68 over the cleared area
    } else {
      OLED::fillArea(0, 16, 56, 32, 0); // clear the area
      OLED::setCursor(12, 20);          // y=4 centres the 24px temp; x=12 nudges it one digit right
    }
    // If we have a tip connected draw the temp, if not we leave it blank
    if (!tipDisconnectedDisplay) {
      // draw in the temp
      if (!(getSettingValue(SettingsOptions::CoolingTempBlink) && (xTaskGetTickCount() % 1000 < 300))) {
        if (OLED::getRotation()) {
          OLED::setCursor(OLED::getCursorX() + 4, 20);
        } else {
          OLED::setCursor(OLED::getCursorX() - 4, 20);
        }
        ui_draw_tip_temperature(true, FontStyle::LARGE); // draw in the temp
      }
    } else {
      // Draw in missing tip symbol
      if (OLED::getRotation()) {
        // in right handed mode we want to draw over the first part
        OLED::drawArea(56, 16, 56, 32, disconnectedTipF);
      } else {
        OLED::drawArea(0, 16, 56, 32, disconnectedTip);
      }
    }
  }
}

#endif