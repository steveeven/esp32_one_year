/*
 * lcd.cpp
 */

#include "lcd.h"

// Use ESP32 VSPI by default
SPIClass lcdSPI(VSPI);

// -------------------------
// Low-level helpers
// -------------------------

void LCD_WriteCommand(uint8_t cmd)
{
    digitalWrite(LCD_DC, LOW);
    digitalWrite(LCD_CS, LOW);

    lcdSPI.transfer(cmd);

    digitalWrite(LCD_CS, HIGH);
}
void LCD_SetWindow(uint16_t x, uint16_t y, uint16_t w, uint16_t h) {
    uint16_t x_end = x + w - 1;
    uint16_t y_end = y + h - 1;

    // We don't use beginTransaction here to avoid interrupting the main flow
    LCD_WriteCommand(0x2A); // Column
    LCD_WriteData(x >> 8); LCD_WriteData(x & 0xFF);
    LCD_WriteData(x_end >> 8); LCD_WriteData(x_end & 0xFF);

    LCD_WriteCommand(0x2B); // Row
    LCD_WriteData(y >> 8); LCD_WriteData(y & 0xFF);
    LCD_WriteData(y_end >> 8); LCD_WriteData(y_end & 0xFF);
}

void LCD_WriteData(uint8_t data)
{
    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);

    lcdSPI.transfer(data);

    digitalWrite(LCD_CS, HIGH);
}

void LCD_WriteDataBuffer(uint8_t *data, uint32_t len)
{
    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);

    for (uint32_t i = 0; i < len; i++) {
        lcdSPI.transfer(data[i]);
    }

    digitalWrite(LCD_CS, HIGH);
}

// -------------------------
// Reset
// -------------------------

void LCD_Reset(void) {
    LCD_WriteCommand(0x01); // Software Reset
    delay(150);
}

// -------------------------
// Backlight
// -------------------------

void LCD_SetBacklight(bool on)
{
    digitalWrite(LCD_BL, on ? HIGH : LOW);
}

// -------------------------
// Initialization sequence (ST7796S)
// -------------------------

void LCD_Init(void)
{
    SPISettings settings(20000000, MSBFIRST, SPI_MODE0);
    // Pin setup
    pinMode(LCD_CS, OUTPUT);
    pinMode(LCD_DC, OUTPUT);
    pinMode(LCD_BL, OUTPUT);

    digitalWrite(LCD_CS, HIGH);
    digitalWrite(LCD_DC, HIGH);

    LCD_SetBacklight(true);

    // SPI init
    lcdSPI.begin(14, 12, 13, LCD_CS);
    // SCK=14, MISO=12, MOSI=13, CS=15

    // Reset
    LCD_Reset();

    // ---------------- ST7796S INIT ----------------

    LCD_WriteCommand(0x11); // Sleep out
    delay(120);

    LCD_WriteCommand(0x36);
    LCD_WriteData(0x28); // Keep 0x28 for Landscape/BGR as requested

    // Add this to boost brightness/clarity
    LCD_WriteCommand(0xC5); 
    LCD_WriteData(0x24); // Slightly higher VCOM than your previous 0x20

    LCD_WriteCommand(0x3A);
    LCD_WriteData(0x55); // RGB565

    LCD_WriteCommand(0xF0);
    LCD_WriteData(0xC3);

    LCD_WriteCommand(0xF0);
    LCD_WriteData(0x96);

    LCD_WriteCommand(0xB4);
    LCD_WriteData(0x01);

    LCD_WriteCommand(0xB7);
    LCD_WriteData(0xC6);

    LCD_WriteCommand(0xC0);
    LCD_WriteData(0x80);
    LCD_WriteData(0x45);

    LCD_WriteCommand(0xC1);
    LCD_WriteData(0x13);

    LCD_WriteCommand(0xC2);
    LCD_WriteData(0xA7);

    LCD_WriteCommand(0xC5);
    LCD_WriteData(0x20);

    LCD_WriteCommand(0xE0);
    uint8_t gamma1[] = {
        0xD0,0x08,0x0F,0x06,0x06,0x33,0x30,0x33,
        0x47,0x17,0x13,0x13,0x2B,0x31
    };
    LCD_WriteDataBuffer(gamma1, sizeof(gamma1));

    LCD_WriteCommand(0xE1);
    uint8_t gamma2[] = {
        0xD0,0x0A,0x11,0x0B,0x09,0x07,0x2F,0x33,
        0x47,0x38,0x15,0x16,0x2C,0x32
    };
    LCD_WriteDataBuffer(gamma2, sizeof(gamma2));

    delay(120);
    LCD_WriteCommand(0x29); // Display ON
    lcdSPI.endTransaction();
}