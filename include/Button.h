#pragma once

#include <Arduino.h>

class Button
{
public:
    Button(int pin);
    void init();
    bool isPressed();

private:
    const int BUTTON_PIN;
    unsigned long lastButtonTime = 0;
    static constexpr unsigned long DEBOUNCE_TIME = 30;
    bool lastButtonState = HIGH;
    bool lastReading = HIGH;
};