

#include <Arduino.h>
#include "rotary_encoder.h"
#include "defines.h"

//variable to keep track of the timing of recent interrupts 
volatile unsigned long Encoder_last_CLK_time = 0; 

//variable to count the encoder increments 
volatile int16_t Encoder_Pos = 0;

//variable to see if there has been a event on the rotery encoder
volatile bool Encoder_newData = 0;

//funktion to read the Stepps that have been taken with optional reset
int16_t encoder_Steps(bool reset){
  int16_t _Encoder_Pos = Encoder_Pos;
  if (reset){
    Encoder_Pos = 0;
  }
  #ifdef debug_Encoder
    Serial.printf("[%lu] Encoder Setps: %i \n",millis(),_Encoder_Pos);
  #endif
  return _Encoder_Pos;
}

//funktion to read the Stepps that have been taken
int16_t encoder_Steps(){
  int16_t _Encoder_Pos = Encoder_Pos;
  Encoder_Pos = 0;
  #ifdef debug_Encoder
    Serial.printf("[%lu] Encoder Setps: %i \n",millis(),_Encoder_Pos);
  #endif
  return _Encoder_Pos;
}


//isr to handel the encoder stepps
void IRAM_ATTR encoder_interrupt_change(void){
  volatile unsigned long CLK_time = micros();
  if(digitalRead(Encoder_CLK)){ //see if Clock was rising
    if (CLK_time - Encoder_last_CLK_time > 250){ //check for debouncing
      Encoder_newData = 1;
      if (digitalRead(Encoder_DT)){ //Read Clock Line and Count steps
        #ifdef debug_Encoder
          Serial.println("[%lum] Encoder LT\n",CLK_time);
        #endif
        Encoder_Pos --;
      }else{
        #ifdef debug_Encoder
          Serial.println("[%lum] Encoder RT\n",CLK_time);
        #endif
        Encoder_Pos ++;
      }
    } 
    #ifdef debug_Encoder
      else{
        Serial.println("[%lum] Encoder debounce\n",CLK_time);
      }
    #endif
  }
  Encoder_last_CLK_time = CLK_time; // Timing for debouncing for rising and faling input
}

//setup
void encoder_setup(){
  pinMode(Encoder_DT,INPUT);
  pinMode(Encoder_CLK,INPUT);
  attachInterrupt(Encoder_CLK,encoder_interrupt_change,CHANGE);
  #ifdef debug_Encoder
    Serial.printf("[%lu] Encoder setup\n",millis());
  #endif
}


