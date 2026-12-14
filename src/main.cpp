#include <Arduino.h>
#include "NTC.h"
#include "TFTDisplay.h"
#include "averaging.h"
#include "app_data.h"
#include "Button.h"

TFTDisplay tftDisplay;
NTC ntc(34, 32);
Button button(17);
constexpr unsigned long SENSOR_INTERVAL = 2000;
unsigned long lastSensorTime = 0;

constexpr int MICROPHONE_PIN = 35;
constexpr int CLAP_THRESHOLD = 3000;
constexpr unsigned long CLAP_LOCKOUT = 800;
unsigned long lastClapTime = 0;

float readBatteryVoltage()
{
    int totalMillivolts = 0;
    constexpr int SAMPLES = 30;

    for (int i = 0; i < SAMPLES; ++i)
    {
        totalMillivolts += analogReadMilliVolts(32);
        delay(10);
    }

    return 2.0f * (static_cast<float>(totalMillivolts) / SAMPLES);
}

void setup()
{
    Serial.begin(115200);

    tftDisplay.init();
    button.init(); 
    ntc.init();
    tftDisplay.setCurrentPage(Screen::TEMPERATURE_CHART);

    Serial.println("Temperaturstation gestartet");
}

void loop()
{   
    static int averageCount = 0;
    unsigned long now = millis();

    if (now - lastSensorTime >= SENSOR_INTERVAL)
    {
        lastSensorTime = now;

        float ucc = readBatteryVoltage();
        float temperature = ntc.measure(ucc);
        averaging_update(temperature);

        update_appData(temperature);

        Serial.print("Aussentemperatur: ");
        Serial.print(temperature, 1);
        Serial.println(" °C");
        if (averageCount++ % AVERAGE_COUNT == 0) // Update display every 5 readings
        {
            Serial.print ("Durchschnittstemperatur: ");
            Serial.print(app.averageTemperature, 1);
            Serial.println(" °C");
            tftDisplay.setMeasurements(app.averageTemperature, 0);
        }
    }

    if (button.isPressed())
    {
        Serial.println("Button pressed, switching page");
        tftDisplay.nextPage();
    }

    static unsigned long windowStart = millis();

    static int minValue = 4095;
    static int maxValue = 0;
  

    int reading = analogRead(MICROPHONE_PIN);

    minValue = min(minValue, reading);
    maxValue = max(maxValue, reading);

    if (millis() - windowStart >= 100)
    {
        int amplitude = maxValue - minValue;
        //Serial.println("Amplitude: " + String(amplitude));

        if (amplitude > CLAP_THRESHOLD && millis() - lastClapTime > CLAP_LOCKOUT)
        {
            Serial.println("Klatsch erkannt!");
            Serial.print("Amplitude: ");
            Serial.println(amplitude);
            lastClapTime = millis();
          
            tftDisplay.nextPage();
        
        }

        minValue = 4095;
        maxValue = 0;

        windowStart = millis();
    }
}