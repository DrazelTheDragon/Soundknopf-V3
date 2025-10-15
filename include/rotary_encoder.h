#pragma once
// header fiel for rotary_encoder.cpp


#include <Arduino.h>


void encoder_setup();
int16_t encoder_Steps(bool reset);
int16_t encoder_Steps();

extern volatile bool Encoder_newData;

