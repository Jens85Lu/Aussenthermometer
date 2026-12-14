#pragma once

constexpr int HISTORY_SIZE = 1008;

struct AppData
{
    // Aktuelle Temperatur
    float temperature = 0.0f;
    // Durchschnittstemperatur der letzten  Messungen
    float averageTemperature = 0.0f;
    // Temperaturhistorie: 7 Tage bei 10 Minuten Abstand
    float temperatureHistory[HISTORY_SIZE] = {};

    int historyIndex = -1;
    int validSamples = 0;
};

void update_appData(float temperature);

extern AppData app;