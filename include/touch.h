#ifndef TOUCH_H
#define TOUCH_H

#include <Arduino.h>

// Pins from the E32R40T Specification
#define TOUCH_CS   33
#define TOUCH_IRQ  36 // XPT2046 Interrupt Pin (Active Low)

void Touch_Init();
bool Touch_IsPressed();
bool Touch_CheckDoubleTap(bool &singleTapDetected);

#endif