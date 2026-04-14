#include "lcd.h"

SPIClass lcdSPI(VSPI);

void LCD_DrawFillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    LCD_SetWindow(x, y, w, h);
    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);

    uint8_t colorHigh = color >> 8;
    uint8_t colorLow = color & 0xFF;

    for (uint32_t i = 0; i < (uint32_t)w * h; i++) {
        lcdSPI.transfer(colorHigh);
        lcdSPI.transfer(colorLow);
    }
    digitalWrite(LCD_CS, HIGH);
}

void LCD_WriteCommand(uint8_t cmd) {
    digitalWrite(LCD_DC, LOW);
    digitalWrite(LCD_CS, LOW);
    lcdSPI.transfer(cmd);
    digitalWrite(LCD_CS, HIGH);
}

void LCD_WriteData(uint8_t data) {
    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);
    lcdSPI.transfer(data);
    digitalWrite(LCD_CS, HIGH);
}

void LCD_WriteDataBuffer(uint8_t *data, uint32_t len) {
    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);
    lcdSPI.writeBytes(data, len); 
    digitalWrite(LCD_CS, HIGH);
}

void LCD_SetBacklight(bool on) {
    pinMode(LCD_BL, OUTPUT);
    digitalWrite(LCD_BL, on ? HIGH : LOW);
}

void LCD_SetWindow(uint16_t x, uint16_t y, uint16_t w, uint16_t h) {
    uint16_t x_end = x + w - 1;
    uint16_t y_end = y + h - 1;

    LCD_WriteCommand(0x2A); // Column
    LCD_WriteData(x >> 8); LCD_WriteData(x & 0xFF);
    LCD_WriteData(x_end >> 8); LCD_WriteData(x_end & 0xFF);

    LCD_WriteCommand(0x2B); // Row
    LCD_WriteData(y >> 8); LCD_WriteData(y & 0xFF);
    LCD_WriteData(y_end >> 8); LCD_WriteData(y_end & 0xFF);

    LCD_WriteCommand(0x2C); // Memory Write
}

void LCD_FillScreen(uint16_t color) {
    LCD_SetWindow(0, 0, LCD_WIDTH, LCD_HEIGHT);
    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);
    
    // Send pixels in chunks for speed
    uint8_t high = color >> 8;
    uint8_t low = color & 0xFF;
    for (uint32_t i = 0; i < (LCD_WIDTH * LCD_HEIGHT); i++) {
        lcdSPI.transfer(high);
        lcdSPI.transfer(low);
    }
    digitalWrite(LCD_CS, HIGH);
}

void LCD_FillScreenQuick(uint16_t color) {
    LCD_SetWindow(0, 0, LCD_WIDTH, LCD_HEIGHT);
    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);

    // Increase speed to 40MHz for the transfer
    lcdSPI.beginTransaction(SPISettings(40000000, MSBFIRST, SPI_MODE0));

    // Prepare one line of pixels (480 pixels)
    // We swap the bytes here because SPI sends MSB first
    uint16_t lineBuffer[LCD_WIDTH];
    uint16_t swappedColor = (color >> 8) | (color << 8); 
    for (int x = 0; x < LCD_WIDTH; x++) {
        lineBuffer[x] = swappedColor;
    }

    // Write the buffer to the LCD row by row
    // writeBytes is much faster than individual transfer calls
    for (uint16_t y = 0; y < LCD_HEIGHT; y++) {
        lcdSPI.writeBytes((uint8_t*)lineBuffer, LCD_WIDTH * 2);
    }

    lcdSPI.endTransaction();
    digitalWrite(LCD_CS, HIGH);
}
void LCD_Reset(void) {
    if (LCD_RST != -1) {
        pinMode(LCD_RST, OUTPUT);
        digitalWrite(LCD_RST, LOW);
        delay(20);
        digitalWrite(LCD_RST, HIGH);
        delay(150);
    }
    LCD_WriteCommand(0x01); // Software Reset
    delay(150);
}

void LCD_Init(void) {
    pinMode(LCD_CS, OUTPUT);
    pinMode(LCD_DC, OUTPUT);
    digitalWrite(LCD_CS, HIGH);
    digitalWrite(LCD_DC, HIGH);

    LCD_SetBacklight(true);

    // SCK=14, MISO=12, MOSI=13
    lcdSPI.begin(14, 12, 13, -1); 

    LCD_Reset();

    lcdSPI.beginTransaction(SPISettings(40000000, MSBFIRST, SPI_MODE0));

    LCD_WriteCommand(0x11); // Sleep out
    delay(120);

    LCD_WriteCommand(0x36);
    LCD_WriteData(0x28); // Landscape

    LCD_WriteCommand(0x3A);
    LCD_WriteData(0x55); // 16-bit color

    // ST7796S Specific configuration
    LCD_WriteCommand(0xF0); LCD_WriteData(0xC3);
    LCD_WriteCommand(0xF0); LCD_WriteData(0x96);
    LCD_WriteCommand(0xB4); LCD_WriteData(0x01);
    LCD_WriteCommand(0xB7); LCD_WriteData(0xC6);
    LCD_WriteCommand(0xC0); LCD_WriteData(0x80); LCD_WriteData(0x45);
    LCD_WriteCommand(0xC1); LCD_WriteData(0x13);
    LCD_WriteCommand(0xC2); LCD_WriteData(0xA7);
    LCD_WriteCommand(0xC5); LCD_WriteData(0x20);

    LCD_WriteCommand(0xE0); // Positive Gamma
    uint8_t g1[] = {0xD0,0x08,0x0F,0x06,0x06,0x33,0x30,0x33,0x47,0x17,0x13,0x13,0x2B,0x31};
    LCD_WriteDataBuffer(g1, sizeof(g1));

    LCD_WriteCommand(0xE1); // Negative Gamma
    uint8_t g2[] = {0xD0,0x0A,0x11,0x0B,0x09,0x07,0x2F,0x33,0x47,0x38,0x15,0x16,0x2C,0x32};
    LCD_WriteDataBuffer(g2, sizeof(g2));

    LCD_WriteCommand(0x29); // Display ON
    delay(120);

    lcdSPI.endTransaction();
}