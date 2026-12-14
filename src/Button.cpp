
#include "Button.h"


Button::Button(int pin)
    : BUTTON_PIN(pin)
{
}

void Button::init()
{
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    lastButtonState = HIGH;
}


bool Button::isPressed()
{
    bool reading = digitalRead(BUTTON_PIN);
    unsigned long now = millis();

    if (reading != lastReading)
    {
        lastButtonTime = now;
        lastReading = reading;
    }

    if (now - lastButtonTime >= DEBOUNCE_TIME)
    {
        if (reading != lastButtonState)
        {
            lastButtonState = reading;

            return reading == LOW;
        }
    }

    return false;
}

