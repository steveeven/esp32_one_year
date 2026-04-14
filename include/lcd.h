/*
 * lcd.h
 *
 *  Created on: Jan 1, 2023
 *      Author: evans
 */
#ifndef LCD_H
#define LCD_H

#include <Arduino.h>
#include <SPI.h>

#define LCD_WIDTH  480
#define LCD_HEIGHT 320

// GPIO pin definitions
#define LCD_CS   15
#define LCD_DC    2
#define LCD_RST   -1    // <--- Connect LCD Reset to ESP32 Pin 4
#define LCD_BL   27

extern SPIClass lcdSPI;


void LCD_DrawFillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void LCD_Init(void);
void LCD_WriteCommand(uint8_t cmd);
void LCD_WriteData(uint8_t data);
void LCD_WriteDataBuffer(uint8_t *data, uint32_t len);
void LCD_Reset(void);
void LCD_SetBacklight(bool on);
void LCD_SetWindow(uint16_t x, uint16_t y, uint16_t w, uint16_t h);
void LCD_FillScreen(uint16_t color);
void LCD_FillScreenQuick(uint16_t color);

#endif