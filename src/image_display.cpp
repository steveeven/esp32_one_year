/*
 * image_display.cpp
 */

#include <Arduino.h>
#include <LittleFS.h>
#include <TJpg_Decoder.h>
#include "lcd.h"

// Forward declaration
bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap);

// JPEG decoder output callback
bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap)
{
    if (y >= LCD_HEIGHT || x >= LCD_WIDTH) return 0;

    LCD_SetWindow(x, y, w, h);

    // Drop to 15MHz and stay in MODE0 for stability
    lcdSPI.beginTransaction(SPISettings(15000000, MSBFIRST, SPI_MODE0));
    
    digitalWrite(LCD_DC, LOW);
    digitalWrite(LCD_CS, LOW);
    lcdSPI.transfer(0x2C); 
    digitalWrite(LCD_DC, HIGH);

    uint32_t len = w * h;
    for (uint32_t i = 0; i < len; i++) {
        uint16_t pixel = bitmap[i];
        // High Byte then Low Byte is the safest for ST7796S
        lcdSPI.transfer(pixel >> 8);   
        lcdSPI.transfer(pixel & 0xFF); 
    }

    digitalWrite(LCD_CS, HIGH);
    lcdSPI.endTransaction();
    return 1;
}

// Initialize image system
void Image_Init() {
    if (!LittleFS.begin(true)) return;
    
    // This MUST be true if you are seeing "neon" sharp edges
    TJpgDec.setSwapBytes(true); 
    TJpgDec.setCallback(tft_output);
}

// Draw JPEG from file
void Image_Draw(const char *filename)
{
    File jpgFile = LittleFS.open(filename, "r");

    if (!jpgFile) {
        Serial.println("❌ Failed to open image");
        return;
    }

    Serial.println("✅ Image opened");

    size_t fileSize = jpgFile.size();
    Serial.printf("Image size: %d bytes\n", fileSize);

    jpgFile.close();
    TJpgDec.setJpgScale(1);

    // Pass 'LittleFS' as the 4th argument here!
    bool result = TJpgDec.drawFsJpg(0, 0, filename, LittleFS);

    if (result) {
        Serial.println("✅ TJpgDec started successfully");
    } else {
        Serial.println("❌ TJpgDec failed to decode");
    }
}