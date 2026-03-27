/**
 * main.cpp
 */
    

#include <Arduino.h>
#include "lcd.h"

void Image_Init();
void Image_Draw(const char *filename);

void setup() {
    Serial.begin(115200);
    
    LCD_Init();
    delay(100); 

    // CPU at max speed for the decoder
    setCpuFrequencyMhz(240);

    Image_Init();
    
    // Switch back to real pixels in tft_output before running this!
    Image_Draw("/unicorn.jpg"); 
}

void loop() {
}