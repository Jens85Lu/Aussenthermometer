#include <Arduino.h>
#include "NTC.h"


NTC::NTC(int ntcPin): _ntcPin(ntcPin)
    {
        
    }

void NTC::init() {
    analogReadResolution(12);
    analogSetPinAttenuation(_ntcPin, ADC_11db);
}

float NTC::measure(float uccMillivolts, float ntcMillivolts) {
    float resistance = toR(ntcMillivolts, uccMillivolts);

    // Serial.print("UCC: ");
    // Serial.print(uccMillivolts, 1);
    // Serial.print(" mV | NTC: ");
    // Serial.print(ntcMillivolts, 1);
    // Serial.print(" mV | R: ");
    // Serial.print(resistance, 1);
    // Serial.println(" Ohm");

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
