#include "app_data.h"
#include "EMA.h"
#include "config.h"

static EMA ema(static_cast<float>(EMA_TAU), static_cast<float>(SENSOR_INTERVAL));

AppData app;

bool update_appData(float temperature)
{
    app.temperature = ema.update(temperature);

    // History update returns true when new history data are added

    static float tempSum = 0.0f;
    static int sampleCount = 0;

    tempSum += temperature;
    sampleCount++;

    if (sampleCount >= HISTORY_AVERAGE_COUNT)
    {
        float average = tempSum / sampleCount;

        app.historyIndex = (app.historyIndex + 1) % HISTORY_SIZE;
        app.temperatureHistory[app.historyIndex] =  average;

        if (app.validSamples < HISTORY_SIZE)
        {
            app.validSamples++;
        }

        tempSum = 0.0f;
        sampleCount = 0;

        return true;
    }

    return false;
    
}