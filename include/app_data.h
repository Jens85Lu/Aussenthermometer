#pragma once
#include "config.h"


struct AppData
{
    // Aktuelle Temperatur
    float temperature = 0.0f;
   
    // Temperaturhistorie: 7 Tage bei 10 Minuten Abstand
    float temperatureHistory[HISTORY_SIZE] = {};

    int historyIndex = -1;
    int validSamples = 0;
};

bool update_appData(float temperature);

void nextDisplayHistory();

int getSecondsUntilTwoHistoryPoints();

extern AppData app;

// Aktuell ausgewähltes Zeitfenster
extern int displayHistoryPoints;