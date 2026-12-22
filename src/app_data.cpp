#include "app_data.h"
#include "EMA.h"
#include "config.h"

static EMA ema(static_cast<float>(EMA_TAU), static_cast<float>(SENSOR_INTERVAL));

AppData app;

static int sampleCount = 0;
int displayHistoryPoints = DISPLAY_HISTORY_1H;

bool update_appData(float temperature)
{
    app.temperature = ema.update(temperature);

    // Update returns true when new history data are added

    static float tempSum = 0.0f;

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
        // new history update
        return true;
    }

    return false;
}

int getSecondsUntilTwoHistoryPoints()
{
    int missingSamples =
        (2 - app.validSamples) * HISTORY_AVERAGE_COUNT - sampleCount;

    if (missingSamples < 0)
        missingSamples = 0;

    return missingSamples * SENSOR_INTERVAL / 1000;
}

void nextDisplayHistory()
{
    if (displayHistoryPoints == DISPLAY_HISTORY_1H)
        displayHistoryPoints = DISPLAY_HISTORY_6H;

    else if (displayHistoryPoints == DISPLAY_HISTORY_6H)
        displayHistoryPoints = DISPLAY_HISTORY_24H;

    else if (displayHistoryPoints == DISPLAY_HISTORY_24H)
        displayHistoryPoints = DISPLAY_HISTORY_4D;

    else
        displayHistoryPoints = DISPLAY_HISTORY_1H;
}