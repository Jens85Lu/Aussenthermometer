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


bool NTC::calib(float temp1, float temp1_ref,
                float temp2, float temp2_ref)
{
    // Celsius in Kelvin umrechnen
    temp1     += 273.15f;
    temp1_ref += 273.15f;
    temp2     += 273.15f;
    temp2_ref += 273.15f;

    // Gültige Temperaturen prüfen
    if (!isfinite(temp1) || !isfinite(temp1_ref) ||
        !isfinite(temp2) || !isfinite(temp2_ref) ||
        temp1 <= 0 || temp1_ref <= 0 ||
        temp2 <= 0 || temp2_ref <= 0)
    {
        return false;
    }

    float x1 = 1.0f / temp1_ref;
    float x2 = 1.0f / temp2_ref;
    float x0 = 1.0f / _T0;

    // Vermeidung einer Division durch nahezu null
    if (fabsf(x1 - x2) < 1e-7f)
        return false;

    // Logarithmierte Widerstände aus bisheriger Kennlinie
    float y1 = logf(_R0) + _beta * (1.0f / temp1 - x0);
    float y2 = logf(_R0) + _beta * (1.0f / temp2 - x0);

    // Neue Parameter berechnen
    float newBeta = (y1 - y2) / (x1 - x2);

    float newR0 = expf(
        (y2 * x1 - y1 * x2 + x0 * (y1 - y2))
        / (x1 - x2)
    );

    if (!isfinite(newBeta) || !isfinite(newR0) ||
        newBeta <= 0 || newR0 <= 0)
    {
        return false;
    }

    // Parameter übernehmen
    _beta = newBeta;
    _R0 = newR0;

    Serial.printf("Neuer Beta-Wert: %.2f\n", _beta);
    Serial.printf("Neuer R0-Wert: %.2f\n", _R0);

    return true;
}
