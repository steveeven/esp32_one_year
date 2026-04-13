#include "touch.h"

void Touch_Init() {
    pinMode(TOUCH_CS, OUTPUT);
    digitalWrite(TOUCH_CS, HIGH); // Keep CS high to avoid SPI interference
    pinMode(TOUCH_IRQ, INPUT);    // Pulls LOW when touched
}

bool Touch_IsPressed() {
    return digitalRead(TOUCH_IRQ) == LOW;
}

bool Touch_CheckDoubleTap(bool &singleTapDetected) {
    static unsigned long lastTapTime = 0;
    static bool isTouching = false;
    static bool waitingForSecondTap = false;
    
    singleTapDetected = false; 
    bool currentlyTouching = Touch_IsPressed();
    unsigned long currentTime = millis();

    if (currentlyTouching && !isTouching) { // Finger just hit the glass
        isTouching = true;

        // check if this is a double tap (within 500ms of the last tap)
        if (waitingForSecondTap && (currentTime - lastTapTime < 500)) {
            waitingForSecondTap = false;
            return true; // DOUBLE TAP detected
        } else {
            lastTapTime = currentTime;
            waitingForSecondTap = true;
        }
    } 
    else if (!currentlyTouching && isTouching) { // Finger just lifted
        isTouching = false;
    }

    // If we were waiting for a second tap but it never came, 
    // it was just a regular single tap.
    if (waitingForSecondTap && (currentTime - lastTapTime > 500)) {
        waitingForSecondTap = false;
        singleTapDetected = true; // SINGLE TAP detected
    }

    return false;
}