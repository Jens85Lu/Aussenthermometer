#include "Bodenfeuchte.h"
#include <Arduino.h>

constexpr float DRY_RATIO= 1.08f; // Adjust this value based on your calibration
constexpr float WET_RATIO = 0.27f; // Adjust this value based on your calibration

Bodenfeuchte::Bodenfeuchte(int pin)
    : _soilPin(pin)
    {
    }

void Bodenfeuchte::init() {
    analogReadResolution(12);
    analogSetPinAttenuation(_soilPin, ADC_11db);
}

int Bodenfeuchte::measure(float uccMillivolts) {
    constexpr int SAMPLES = 30;
    int total = 0;
    for (int i = 0; i < SAMPLES; ++i) {
        total += analogReadMilliVolts(_soilPin);
        delay(10);
    }
    float average = static_cast<float>(total) / SAMPLES;
    float ratio = average / uccMillivolts;
    Serial.printf("GPIO33 raw: %d\n", average);
    float feuchte = (DRY_RATIO - ratio) / (DRY_RATIO - WET_RATIO) * 100.0f;

    feuchte = constrain(feuchte, 0.0f, 100.0f);

    return static_cast<int>(feuchte);
}