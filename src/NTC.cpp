#include <Arduino.h>
#include "NTC.h"


NTC::NTC(int ntcPin, int uccPin): _ntcPin(ntcPin), _uccPin(uccPin)
    {
        
    }

void NTC::init() {
    analogReadResolution(12);
    analogSetPinAttenuation(_ntcPin, ADC_11db);
    analogSetPinAttenuation(_uccPin, ADC_11db);
}

float NTC::measure(float uccMillivolts) {
    constexpr int SAMPLES = 30;
    int totalMillivolts = 0;
    for (int i = 0; i < SAMPLES; ++i) {
        totalMillivolts += analogReadMilliVolts(_ntcPin);
        delay(10);
    }
    float averageMillivolts = static_cast<float>(totalMillivolts) / SAMPLES;

    float resistance = toR(averageMillivolts, uccMillivolts);

    if (isnan(resistance)) {
        return NAN;
    }

    return toTemperature(resistance);
}

float NTC::toR(float millivolts, float uccMillivolts) {
    
    
    constexpr float R_FIXED = 10000.0f;

    if (millivolts <= 0 || millivolts >= uccMillivolts)
    {
        return NAN;
    }

    return R_FIXED * millivolts / (uccMillivolts - millivolts);
}

float NTC::toTemperature(float resistance)
{
    float temperatureK = 1.0f /
        (1.0f / _T0 + (1.0f / _beta) * log(resistance / _R0));

    return temperatureK - 273.15f;
}