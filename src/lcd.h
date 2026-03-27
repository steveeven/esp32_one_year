/*
 * lcd.h
 */

#ifndef LCD_H
#define LCD_H

#include <Arduino.h>
#include <SPI.h>

// Screen dimensions
#define LCD_WIDTH  480
#define LCD_HEIGHT 320

// GPIO pin definitions (from your hardware doc)
#define LCD_CS   15
#define LCD_DC    2
#define LCD_RST  -1   // Using EN reset (handled by board reset)
#define LCD_BL   27

// Function declarations
void LCD_Init(void);
void LCD_WriteCommand(uint8_t cmd);
void LCD_WriteData(uint8_t data);
void LCD_WriteDataBuffer(uint8_t *data, uint32_t len);
void LCD_Reset(void);
void LCD_SetBacklight(bool on);
void LCD_SetWindow(uint16_t x, uint16_t y, uint16_t w, uint16_t h);

// SPI instance for LCD
void LCD_WriteCommand(uint8_t cmd);
void LCD_WriteData(uint8_t data);
extern SPIClass lcdSPI;

#endif