#include <Arduino.h>
#include <Audio.h>
#include "card.h"
#include "audio.h"
#include "defines.h"

TaskHandle_t audio_task_handle;
Audio audio;

int8_t volume = 10;


void audio_task(void *parameter){
    const TickType_t xDelay = 5 / portTICK_PERIOD_MS;
    while (1){
        audio.loop();
        if (!audio.isRunning()) {
            vTaskDelay( xDelay );
        }
    }
}


//plays an adiofile
void audio_playFile(const char* filePath){
    audio.connecttoFS(SD,filePath);
    //Audio_Playtime = audio.getAudioFileDuration();
}

//function to adjust the Volume by a certain ammount
void audio_adjustVolume(int8_t volumeAdjust){
    if (volumeAdjust==0){
        return;
    }
    
    volume += volumeAdjust;
    volume = CLAMP(volume,0,21);
    audio.setVolume(volume);
    #ifdef debug_Audio
        Serial.printf("[%lum] Addjusted volume by: %i. New volume is: %i\n",millis(),volumeAdjust,volume);
    #endif
}

//set Volume
void audio_setVolume(int8_t volume_){
    volume = CLAMP(volume_,0,21);
    audio.setVolume(volume);
    #ifdef debug_Audio
        Serial.printf("[%lum] Set volume to: %i.\n",millis(),volume_);
    #endif
}

//get Volume
uint8_t audio_getVolume(){
    return volume;
}

bool audio_isPlaying(){
    return audio.isRunning();
}

//returns how much of the audio file has played. from 0 to 1 
float audio_PercentOfFilePlayed(){
    uint32_t time_Played = audio.getAudioCurrentTime();
    uint32_t time_total = audio.getAudioFileDuration();
    if(time_Played == 0)
    {return 0;}
    if(time_Played >= time_total)
    {return 1;}
    float playpercent = time_Played/time_total;

    return playpercent;
}

uint32_t audio_getTimePlayed(){
    return audio.getAudioCurrentTime();
}

uint32_t audio_getTotalFileTIme(){
    return audio.getAudioFileDuration();
}



//Initialise the audio stuff
void audio_init() {
    audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
    audio.forceMono(true);
    audio.setVolume(volume); // 0...21
    xTaskCreatePinnedToCore(
        audio_task,            /* Function to implement the task */
        "audioplay",           /* Name of the task */
        5000,                  /* Stack size in words */
        NULL,                  /* Task input parameter */
        2 | portPRIVILEGE_BIT, /* Priority of the task */
        &audio_task_handle,    /* Task handle. */
        1                      /* Core where the task should run */
    );
    #ifdef debug_Audio
        Serial.printf("[%lum] Started audio_task\n",millis());
    #endif

    audio.getAudioCurrentTime();
}

