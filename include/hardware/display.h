#pragma once

#include "hardware/lgfx_config.hpp"

extern LGFX tft;

void displayInit();
void displaySetSleeping(bool sleeping);
bool displayIsSleeping();
bool displayConsumeTouchTap();
