#include <Arduino.h>
#include "lcd.h"
#include "touch.h"
#include "fonts.h"

// Define some colors for the UI
#define UI_COLOR_MANUAL 0x07E0 // Green
#define UI_COLOR_AUTO   0x001F // Blue

void Image_Init();
void Image_DrawRaw(const char *filename, uint16_t x, uint16_t y, uint16_t w, uint16_t h);

const char* imageFiles[] = {"/4.bin", "/5.bin", "/6.bin"};
const int totalImages = 3;
int currentIdx = 0;
int seqIdx = 0; // For auto mode sequence tracking
bool slideShowActive = true; // Flag to indicate if slideshow is active
bool singleTap = false; // To track single tap state for mode switching

enum Mode { MANUAL, AUTO };
Mode currentMode = MANUAL;
unsigned long lastAutoSwap = 0;

// Helper to draw the mode indicator without redrawing the whole image
void drawStatusIndicator() {
    uint16_t modeColor = (currentMode == MANUAL) ? UI_COLOR_MANUAL : UI_COLOR_AUTO;
    // Draws a 20x20 pixel square at the top-right corner (450, 10)
    // LCD_DrawFillRect(450, 10, 20, 20, modeColor);
}

void nextImage() {
    currentIdx = (currentIdx + 1) % totalImages;
    // Image_DrawRaw(imageFiles[currentIdx], 0, 0, 480, 320);
    // drawStatusIndicator(); // Always re-draw indicator after the image clears the screen
}

void playSequence() {
    // if seqIdx odd, display image according to -1 and /2 
    if (seqIdx % 2 == 1) {
        int imgIdx = (seqIdx - 1) / 2;
        if (imgIdx < totalImages) {
            Image_DrawRaw(imageFiles[imgIdx], 0, 0, 480, 320);
        } else {
            slideShowActive = false; // End of slideshow
        }
    } else {
        int txtIdx = seqIdx / 2;
        // fill screen with black before showing text
        LCD_FillScreen(0x0000);
        if (txtIdx == 0) {
            lcd_print("funny number 67", &Consolas_20ptFontInfo, 0xFFFF, 0x0000, 20, 150);
        } else if (txtIdx == 1) {
            lcd_print("dumbass bitch", &Consolas_20ptFontInfo, 0xFFFF, 0x0000, 20, 150);
        } else if (txtIdx == 2) {
            lcd_print("fuck you ben", &Consolas_20ptFontInfo, 0xFFFF, 0x0000, 20, 150);
        } 
    }
}

void startSlideshow() {
    while (slideShowActive) {
        playSequence();
        seqIdx++;
        for (int i=0; i<800; i++) {
            delay(10); // wait 10ms before checking for double tap, total 8 seconds per slide/text
            // if double tap detected, go to AUTO mode and break loop
            if (Touch_CheckDoubleTap(singleTap)) {
                currentMode = AUTO;
                Serial.println("AUTO mode activated from slideshow");
                break;
            }
        }
        if (!slideShowActive) {
            currentMode = AUTO;
            Serial.println("AUTO mode activated after slideshow");
        }
    }
}

void setup() {
    Serial.begin(115200);
    LCD_Init();
    Touch_Init();
    Image_Init();
    seqIdx = 0;
    startSlideshow();
}

void loop() {
    
}