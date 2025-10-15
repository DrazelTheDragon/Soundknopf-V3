#include <Arduino.h>

#include "defines.h"


#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>



#include "button.h"
#include "rotary_encoder.h"
#include "display.h"
#include "card.h"
#include "audio.h"



unsigned long start_time;
static bool mode = 0;
int AudiofileIndex = 0;

void setup() {
  Serial.begin(115200);
  button_setup();
  encoder_setup();
  display_setup();
  card_setup();
  card_setPlaybackDir("/");
  card_enumeratePlaybackDirectory();
  audio_init();
}


void loop(){
  static bool last_mainButtonState;
  static bool last_uiButtonState;
  static bool last_encoderButtonState;
  button_update();
  
  if (mode){
    AudiofileIndex = AudiofileIndex + encoder_Steps();
    if (AudiofileIndex < 0){
      AudiofileIndex = card_getMaxAudioFiles() -1;
    }
    if (AudiofileIndex > card_getMaxAudioFiles()-1){
      AudiofileIndex = 0;
    }
    
    const char * AudioFileatIndex = card_getFilePathFromIndex(AudiofileIndex);
    display_setFileName(strrchr(AudioFileatIndex,'/')+1);
    display_setIndex(AudiofileIndex);
    

    if (last_mainButtonState==0 && button_main() == 1 && button_ui() == 0 && button_Encoder() == 0){
      mode = 0;
      if (audio.isRunning()){
        audio.stopSong();
        delay(50);
      }
      audio_playFile(AudioFileatIndex);
      delay(10);
      
      display_setMode(dismode_playing);
    }

    if (button_ui() == 1 && last_uiButtonState==0){ //set mode to regular play
      mode = 0;
    }

  }else{
    audio_adjustVolume(encoder_Steps()); 
    if (last_mainButtonState==0 && button_main() == 1 && button_ui() == 0 && button_Encoder() == 0){
      if (audio_isPlaying()){
        audio.stopSong();
        delay(50);
      }
    
      const char * NextAudioFile = card_getRandomFilePath();
      Serial.printf("[%lum]Now playing %s\n", millis(), strrchr(NextAudioFile,'/')+1);
      display_setFileName(strrchr(NextAudioFile,'/')+1);
      audio_playFile(NextAudioFile);
      delay(10);
      display_setMode(dismode_playing);
    }

    if (button_ui() == 1 && last_uiButtonState==0){ //set mode to file select
      mode = 1;
    }
  }
  

  if (button_Encoder()||button_ui()){
    uint8_t updateInCycles = 1;
    if (audio_isPlaying()){
      audio.stopSong();
      updateInCycles = 30;
    }
    display_setMode(dismode_playbackStopped);
    if (mode){
      display_setModeInNCycles(dismode_playFile,updateInCycles);
    }else{
      display_setModeInNCycles(dismode_playing,updateInCycles);
    }
    
    
  }
  
  last_mainButtonState = button_main();
  last_uiButtonState = button_ui();
  last_encoderButtonState = button_Encoder();
  
  delay(10);
}
