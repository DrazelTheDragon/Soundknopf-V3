#include <Arduino.h>
#include "button.h"
#include "defines.h"

bool button_main_ = false;
bool button_ui_ = false;
bool button_Encoder_ = false;

void button_setup(){
    pinMode(_button_main, INPUT);
    pinMode(_button_ui, INPUT);
    pinMode(_button_Encoder, INPUT);
    #ifdef debug_Button
        Serial.printf("[%lu] button setup",millis());
    #endif
}

void button_update(){
    #ifdef debug_Button
        static bool last_button_main_;
        static bool last_button_ui_;
        static bool last_button_Encoder_;
    #endif
    button_main_ = digitalRead(_button_main);
    button_ui_  = digitalRead(_button_ui);
    button_Encoder_ = !digitalRead(_button_Encoder); //inverted, becouse of pullup resitor
    #ifdef debug_Button
        if (last_button_main_!=button_main_||last_button_ui_!=button_ui_||last_button_Encoder_!=button_Encoder_){
            Serial.printf("[%lu] button update: %i, %i, %i\n",millis(),button_main_,button_ui_,button_Encoder_);
        }
        last_button_main_ = button_main_;
        last_button_ui_ = button_ui_;
        last_button_Encoder_ = button_Encoder_;
    #endif
}

//returnfunktions to make values accesable ¯\_(ツ)_/¯

bool button_main(){
    return button_main_;
}

bool button_ui(){
    return button_ui_;
}
bool button_Encoder(){
    return button_Encoder_;
}