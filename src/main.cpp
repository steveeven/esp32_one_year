#include <Arduino.h>
#include "lcd.h"
#include "touch.h"

// Define some colors for the UI
#define UI_COLOR_MANUAL 0x07E0 // Green
#define UI_COLOR_AUTO   0x001F // Blue

void Image_Init();
void Image_DrawRaw(const char *filename, uint16_t x, uint16_t y, uint16_t w, uint16_t h);

const char* imageFiles[] = {"/1.bin", "/2.bin", "/3.bin"};
const int totalImages = 3;
int currentIdx = 0;
int seqIdx = 0; // For auto mode sequence tracking
bool slideShowActive = true; // Flag to indicate if slideshow is active

enum Mode { MANUAL, AUTO };
Mode currentMode = MANUAL;
unsigned long lastAutoSwap = 0;

// Helper to draw the mode indicator without redrawing the whole image
void drawStatusIndicator() {
    uint16_t modeColor = (currentMode == MANUAL) ? UI_COLOR_MANUAL : UI_COLOR_AUTO;
    // Draws a 20x20 pixel square at the top-right corner (450, 10)
    LCD_DrawFillRect(450, 10, 20, 20, modeColor);
}

void nextImage() {
    currentIdx = (currentIdx + 1) % totalImages;
    // Image_DrawRaw(imageFiles[currentIdx], 0, 0, 480, 320);
    // drawStatusIndicator(); // Always re-draw indicator after the image clears the screen
}

void findSequence() {

}

void startSlideshow() {
    findSequence();
    seqIdx++;
    for (int i=0; i<3000; i++) {
        delay(1);
        // if double tap detected, go to AUTO mode and break loop
        if (Touch_CheckDoubleTap()) {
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

void setup() {
    Serial.begin(115200);
    LCD_Init();
    Touch_Init();
    Image_Init();
    seqIdx = 0;
    // Initial draw
    // Image_DrawRaw(imageFiles[currentIdx], 0, 0, 480, 320);
    // drawStatusIndicator();
    startSlideshow();
}

void loop() {
    bool singleTap = false;
    bool doubleTap = Touch_CheckDoubleTap(singleTap);

    if (doubleTap) {
        currentMode = (currentMode == MANUAL) ? AUTO : MANUAL;
        Serial.printf("Mode Swapped: %s\n", (currentMode == AUTO ? "AUTO" : "MANUAL"));
        drawStatusIndicator(); // Update just the indicator
    }

    if (currentMode == MANUAL && singleTap) {
        nextImage();
    }

    if (currentMode == AUTO) {
        if (millis() - lastAutoSwap > 5000) {
            nextImage();
            lastAutoSwap = millis();
        }
    }

    delay(10);
}