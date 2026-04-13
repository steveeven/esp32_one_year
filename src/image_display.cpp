#include <Arduino.h>
#include <LittleFS.h>
#include "lcd.h"

void Image_Init() {
    if (!LittleFS.begin(true)) {
        Serial.println("❌ LittleFS Mount Failed");
        return;
    }
    Serial.println("✅ LittleFS Mounted Successfully");
}

void Image_DrawRaw(const char *filename, uint16_t x, uint16_t y, uint16_t w, uint16_t h) {
    File file = LittleFS.open(filename, "r");
    if (!file) {
        Serial.println("❌ Failed to open image file");
        return;
    }

    uint32_t fileSize = file.size();
    uint32_t expectedSize = w * h * 2; // 2 bytes per pixel

    Serial.printf("File: %s | Size: %d bytes | Expected: %d bytes\n", filename, fileSize, expectedSize);

    if (fileSize < expectedSize) {
        Serial.println("⚠️ WARNING: File is smaller than screen area. It is likely a JPEG or corrupted.");
    }

    // Prepare LCD
    lcdSPI.beginTransaction(SPISettings(20000000, MSBFIRST, SPI_MODE0));
    LCD_SetWindow(x, y, w, h);

    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);

    const size_t bufferSize = 4096; 
    uint8_t buffer[bufferSize];

    while (file.available()) {
        size_t bytesRead = file.read(buffer, bufferSize);
        lcdSPI.writeBytes(buffer, bytesRead);
    }

    digitalWrite(LCD_CS, HIGH);
    lcdSPI.endTransaction();
    file.close();
    Serial.println("✅ Drawing Finished");
}