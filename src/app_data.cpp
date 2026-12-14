#include "app_data.h"

AppData app;

void update_appData(float temperature)
{
    app.temperature = temperature;
    app.averageTemperature = 
        app.temperatureHistory[app.historyIndex]; // Update average temperature with the latest value
}