#include "history.h"
#include "app_data.h"



void history_update(float temperature)
{
    static float tempSum = 0.0f;
    static int sampleCount = 0;

    tempSum += temperature;
    sampleCount++;

    if (sampleCount >= HISTORY_AVERAGE_COUNT)
    {
        float average = tempSum / sampleCount;

        app.historyIndex = (app.historyIndex + 1) % HISTORY_SIZE;
        app.temperatureHistory[app.historyIndex] = average;

        if (app.validSamples < HISTORY_SIZE)
        {
            app.validSamples++;
        }

        tempSum = 0.0f;
        sampleCount = 0;
    }
}