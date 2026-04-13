#ifndef __FONT_H__
#define __FONT_H__

#include <Arduino.h>
#include "lcd.h"

// Font Data Structures
typedef struct {
    uint8_t width;          // Character width in pixels
    uint8_t height;         // Character height in pixels
    uint16_t offset;        // Offset into the bitmap array
} FONT_CHAR_INFO;

typedef struct {
    uint8_t height;          // Font height
    uint8_t start_char;      // First ASCII character in the font
    uint8_t end_char;        // Last ASCII character in the font
    uint8_t space_width;     // Width of a space character
    const FONT_CHAR_INFO *char_info; // Descriptor array
    const uint8_t *bitmap;   // Bitmap array
} FONT_INFO;

// Expose the font objects
extern const FONT_INFO LARGE_NUMBERS_FontInfo; 
extern const FONT_INFO Consolas_20ptFontInfo;

// Your new smart print function
// Example usage: lcd_print("Hello", &Consolas_20ptFontInfo, 0xFFFF, 0x0000, 10, 10);
void lcd_print(const char *message, const FONT_INFO *font, uint16_t fg_color, uint16_t bg_color, uint16_t position_x, uint16_t position_y);

#endif