#pragma once

//#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 oled;

void display_setup();
void display_setMode(uint8_t newMode);
void display_setModeInNCycles(uint8_t newMode, uint16_t CycleCount);
void display_setFileName(char* _fimeName);
void display_setIndex(int _AudiofileIndex);

#define dismode_blank 0
#define dismode_keepScreen 1
#define dismode_SdCardError 2
#define dismode_SdCardScan 3
#define dismode_SdCardInfo 4
#define dismode_playing 5
#define dismode_playbackStopped 6
#define dismode_playFile 7
#define dismode_test 99