
#include <Arduino.h>

#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "display.h"
#include "card.h"
#include "defines.h"
#include "audio.h"

Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
TaskHandle_t display_task_handle;


uint8_t next_display_mode = dismode_blank;
uint16_t next_update_cycles = 0;

uint8_t display_mode = dismode_blank;
int AudiofileIndex_ = 0;
char * fileName = NULL;

char running[] = "-\\|/";

uint32_t currentTime = 0;
uint32_t playTime = 0;

void dispaly_task(void *parameter){
    
    //sets the delay between updates to 35 ms => 28 hz maximun refresh rate
    const TickType_t xDelay = 35 / portTICK_PERIOD_MS; 
    
    //main loop of the task
    while(true){

        oled.setCursor(0, 8);


        switch (display_mode){
        case dismode_blank:
            oled.clearDisplay();
            break;

        case dismode_keepScreen:

            break;

        case dismode_SdCardError:
            oled.clearDisplay();
            oled.print("SD card error\nReseat or insert\n SD card");
            break;

        case dismode_SdCardScan:
            oled.clearDisplay();
            oled.print("Scanning Sd card");
            break;

        case dismode_SdCardInfo:
            oled.clearDisplay();
            oled.printf("Total Size:\n %llu MiB\nFree space:\n %llu MiB\nFound %lu audio Files\nacros %lu folders", 
                        SD.cardSize()/(1024 * 1024), SD.totalBytes()/(1024 * 1024), card_getMaxAudioFiles(), card_getfolderCount());
            display_mode = dismode_keepScreen;
            break;
        
        case dismode_playing:
            
            if (audio_isPlaying()){
                currentTime = audio_getTimePlayed();
                playTime = audio_getTotalFileTIme();
                oled.clearDisplay();

                if (playTime > 0){
                    oled.printf("Now Playing:\n %s\n%lus/%lus", fileName,currentTime,playTime);
                    oled.drawLine(0,50,MAP(currentTime,0,playTime,0,128),50,WHITE);
                }else{
                    oled.printf("Now Playing:\n %s\n%lus", fileName,currentTime);
                }
                
                
            }else{
                oled.clearDisplay();
                oled.printf("%lu files avalable \n in %s", card_getPlayableFileCount(), card_getPlaybackDirectory());
                //display_mode = dismode_test;
            }
                     
            break;
        
        case dismode_playbackStopped:
            oled.clearDisplay();
            oled.print("Playback stoped");
            //display_setModeInNCycles(dismode_test, 120);
            break;

        case dismode_playFile:
            oled.clearDisplay();
            oled.printf("File %i\n %s\n",AudiofileIndex_,fileName);
            break;

        case dismode_test:
            oled.clearDisplay();
            oled.printf("%lu",millis());
            break;

        default:
            oled.clearDisplay();
            oled.printf("Display mode %i\n dose not exist\n", display_mode);
            break;
        }


    oled.fillRect(0, 0, 127, 7, BLACK);
    oled.setTextSize(1);         // set text size
    oled.setTextColor(WHITE);    // set text color
    oled.setCursor(0,0);
    int batteryPercent = MAP(analogRead(battery_pin),battery_LOW,battery_HIGH,0,100);
    if (batteryPercent>100&&false){
        oled.print("Bat: +");
    }else{
        oled.printf("Bat:%i %", CLAMP(batteryPercent,0,100));
    }
    oled.setCursor(64,0);
    oled.printf("Vol:%u", audio_getVolume());
    oled.setCursor(120,0);
    oled.print(running[(millis()/100)%(sizeof(running)-1)]);
    //oled.drawPixel(SCREEN_WIDTH-1,SCREEN_HEIGHT-1,millis()%1000>500);
    oled.display();

    if (next_update_cycles > 0){
        if (next_update_cycles == 1){
            display_mode = next_display_mode;
        }
        next_update_cycles--;
    }
    
    vTaskDelay(xDelay);     //delay
    }
}

void display_setMode(uint8_t newMode){
    #ifdef debug_Display
        Serial.printf("[%lum]Display mode set to %u\n", millis(), display_mode);
    #endif
    display_mode = newMode;
}

void display_setModeInNCycles(uint8_t newMode, uint16_t CycleCount){
    next_display_mode = newMode;
    next_update_cycles = CycleCount;
}

//initilalise the oled display and start the display task
void display_setup(){
    if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3c)) {
        Serial.println("failed to start SSD1306 OLED");
    }
    oled.clearDisplay();
    oled.display();
    oled.setTextWrap(false);
    
    pinMode(battery_pin, INPUT);

    xTaskCreatePinnedToCore(
        dispaly_task,           /* Function to implement the task */
        "dispaly_task",         /* Name of the task */
        32000,                  /* Stack size in words */
        NULL,                   /* Task input parameter */
        1,                      /* Priority of the task */
        &display_task_handle,   /* Task handle. */
        0                       /* Core where the task should run */
  );
}

void display_setFileName(char* _fimeName){
    fileName = _fimeName;
}

void display_setIndex(int _AudiofileIndex){
    AudiofileIndex_ = _AudiofileIndex;
}