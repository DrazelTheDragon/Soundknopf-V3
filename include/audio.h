#pragma once
#include <Arduino.h>
#include "Audio.h"

extern Audio audio;

void audio_init();
void audio_playFile(const char* filePath);
void audio_adjustVolume(int8_t volumeAdjust);
void audio_setVolume(int8_t volume_);
uint8_t audio_getVolume();
bool audio_isPlaying();
float audio_PercentOfFilePlayed();
