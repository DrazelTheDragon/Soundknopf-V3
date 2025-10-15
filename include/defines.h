#include <Arduino.h>


//Debug options
//#define debug_Encoder
//#define debug_Button
//#define debug_Display
//#define debug_Card
//#define debug_Audio


//Battery stuff
#define battery_pin 34

#define battery_LOW 1400  //1400
#define battery_HIGH 2350 //2350

// SD Card Pinout
#define SD_CS          5
#define SPI_MOSI      23    
#define SPI_MISO      19
#define SPI_SCK       18

//i2s dac Pinout
#define I2S_BCLK       26 //DataClock
#define I2S_LRC        27 //LRClock
#define I2S_DOUT       25 //DataIN

//Oled uses defoulf i2c pins
// 21 => SDA
// 22 => SCL
#define SCREEN_WIDTH 128 // OLED width,  in pixels
#define SCREEN_HEIGHT 64 // OLED height, in pixels

//Encode_Pinout
#define Encoder_CLK 35
#define Encoder_DT  32

//Other buttons
#define _button_main     12//Big buzzr button
#define _button_ui       15//Button for userInput
#define _button_Encoder  33//Button from RoteryEncoder



//usefull macros
#define ABS(a) (((a) < 0) ? -(a) : (a))
#define LIMIT(x, lowhigh) (((x) > (lowhigh)) ? (lowhigh) : (((x) < (-lowhigh)) ? (-lowhigh) : (x)))
#define SAT(x, lowhigh) (((x) > (lowhigh)) ? (1.0f) : (((x) < (-lowhigh)) ? (-1.0f) : (0.0f)))
#define SAT2(x, low, high) (((x) > (high)) ? (1.0f) : (((x) < (low)) ? (-1.0f) : (0.0f)))
#define STEP(from, to, step) (((from) < (to)) ? (MIN((from) + (step), (to))) : (MAX((from) - (step), (to))))
#define DEG(a) ((a)*M_PI / 180.0f)
#define RAD(a) ((a)*180.0f / M_PI)
#define SIGN(a) (((a) < 0) ? (-1) : (((a) > 0) ? (1) : (0)))
#define CLAMP(x, low, high) (((x) > (high)) ? (high) : (((x) < (low)) ? (low) : (x)))
#define IN_RANGE(x, low, high) (((x) >= (low)) && ((x) <= (high)))
#define SCALE(value, high, max) MIN(MAX(((max) - (value)) / ((max) - (high)), 0.0f), 1.0f)
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN3(a, b, c) MIN(a, MIN(b, c))
#define MAX3(a, b, c) MAX(a, MAX(b, c))
#define ARRAY_LEN(x) (uint32_t)(sizeof(x) / sizeof(*(x)))
#define MAP(x, in_min, in_max, out_min, out_max) (((((x) - (in_min)) * ((out_max) - (out_min))) / ((in_max) - (in_min))) + (out_min))