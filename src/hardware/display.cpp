#include "hardware/display.h"

#include "hardware/display_font.h"
#include "hardware/touch_tap.h"

LGFX tft;

namespace {
bool s_sleeping = false;
}

void displaySetSleeping(bool sleeping) {
  if (sleeping == s_sleeping) {
    return;
  }
  s_sleeping = sleeping;
  if (sleeping) {
    tft.setBrightness(0);
    tft.fillScreen(config::kColorBlack);
    tft.sleep();
  } else {
    tft.wakeup();
    tft.fillScreen(config::kColorBlack);
    tft.setBrightness(255);
  }
}

bool displayIsSleeping() { return s_sleeping; }

void displayInit() {
  tft.init();
  tft.setRotation(0);
  tft.setBrightness(255);
  tft.setTextWrap(false);
  displayFontInit();
}

bool displayConsumeTouchTap() {
#ifdef PLANE_RADAR_WAVESHARE_S3_TOUCH
  static hardware::TouchTap tap;
  uint16_t x = 0;
  uint16_t y = 0;
  return tap.update(tft.getTouch(&x, &y) != 0, millis());
#else
  return false;
#endif
}
