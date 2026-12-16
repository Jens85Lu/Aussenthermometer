
#include "EMA.h"
#include <cmath>

EMA::EMA(float tau, float sampleInterval)
{
    if (tau <= 0.0f || sampleInterval <= 0.0f)
    {
        alpha = 1.0f;
        return;
    }
    
    alpha = 1.0f - expf(-sampleInterval / tau);
}

float EMA::update(float measurement)
{
    if (!initialized)
    {
        value = measurement;
        initialized = true;
    }
    else
    {
        value = alpha * measurement + (1.0f - alpha) * value;
    }

    return value;
}

void EMA::reset(float newValue)
{
    value = newValue;
    initialized = true;
}
