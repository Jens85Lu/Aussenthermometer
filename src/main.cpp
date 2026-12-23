#include "config.h"
#include <Arduino.h>
#include "NTC.h"
#include "TFTDisplay.h"
#include "app_data.h"
#include "Button.h"

// --------------------------------------------------
// Hardware
// --------------------------------------------------

TFTDisplay tftDisplay;
NTC ntc(34);
Button button(17);


constexpr int MICROPHONE_PIN = 35;

// --------------------------------------------------
// Screen-Saver
// --------------------------------------------------

unsigned long lastInteractionTime = 0;
constexpr unsigned long SCREEN_SAVER_TIMEOUT = 5UL * 60UL * 1000UL; // 5min


// --------------------------------------------------
// Sensor-Messung
// --------------------------------------------------

constexpr unsigned long SAMPLE_INTERVAL = 10;   // Abstand zwischen Messpaaren
constexpr int SENSOR_SAMPLES = 30;              // Anzahl der Messpaare

unsigned long lastSensorTime = 0;

// --------------------------------------------------
// Mikrofon / Klatscherkennung
// --------------------------------------------------

constexpr int CLAP_THRESHOLD = 3000;
constexpr unsigned long CLAP_LOCKOUT = 800;
constexpr unsigned long MIC_SAMPLE_INTERVAL = 1; // Mindestabstand in ms

constexpr unsigned long CLAP_INTERVAL = 400; // ms

bool clapNow = false;
int clapCount = 0;
unsigned long lastClapTime = 0;
// --------------------------------------------------
// Hilfsfunktion: Batteriespannung messen
// --------------------------------------------------

float readBatteryVoltage()
{
    // Spannungsteiler-Faktor 2 berücksichtigen
    return 2.0f * analogReadMilliVolts(32);
}

// --------------------------------------------------
// Setup
// --------------------------------------------------

void setup()
{
    Serial.begin(115200);

    analogSetPinAttenuation(32, ADC_11db);

    tftDisplay.init();
    button.init();

    analogReadResolution(12);
    analogSetPinAttenuation(32, ADC_11db);
    analogSetPinAttenuation(34, ADC_11db);
    ntc.init();

    //Kalibrierung 2 Punkte
    bool success = ntc.calib(21.3f, 20.9f, 2.3f, 0.4f);

    if (success)
    {
        Serial.println("Kalibrierung erfolgreich");
    }
    else
    {
        Serial.println("Kalibrierung fehlgeschlagen");
    }

    Serial.println("Temperaturstation gestartet");

    Serial.println("\n--- Speicherstatus ---");

    Serial.printf("Heap gesamt:             %u Byte\n", ESP.getHeapSize());
    Serial.printf("Heap frei:               %u Byte\n", ESP.getFreeHeap());
    Serial.printf("Heap-Minimum:            %u Byte\n", ESP.getMinFreeHeap());
    Serial.printf("Groesster freier Block:  %u Byte\n", ESP.getMaxAllocHeap());

    Serial.printf("History-Array:           %u Byte\n",
                (unsigned)sizeof(app.temperatureHistory));
        
}

// --------------------------------------------------
// Hauptschleife
// --------------------------------------------------

void loop()
{   
    static unsigned long lastGraphUpdate = 0;

    if (tftDisplay.getCurrentPage() == Screen::TEMPERATURE_CHART &&
        app.validSamples < 2 &&
        millis() - lastGraphUpdate >= 1000)
    {
        lastGraphUpdate = millis();
        tftDisplay.drawCurrentPage();
    }

    // --------------------------------------------------
    // Screen-Saver
    // --------------------------------------------------

    if (tftDisplay.getCurrentPage() != Screen::BLACK_SCREEN &&
        millis() - lastInteractionTime >= SCREEN_SAVER_TIMEOUT)
    {
        tftDisplay.setCurrentPage(Screen::BLACK_SCREEN);
        tftDisplay.turnOff();
    }

    // ==============================================
    // 1. Mikrofon abtasten
    // ==============================================

    static unsigned long lastMicSampleTimeUs = 0;
    static unsigned long maxMicSampleGapUs = 0;
    static unsigned long lastMicDiagnosticTime = millis();

    static bool hasPreviousMicSample = false;

    static unsigned long windowStart = millis();
    static int minValue = 4095;
    static int maxValue = 0;

    // Mikrofon höchstens einmal pro Millisekunde abtasten.
    unsigned long sampleTimeUs = micros();

    if (!hasPreviousMicSample ||
        sampleTimeUs - lastMicSampleTimeUs >= MIC_SAMPLE_INTERVAL * 1000UL)
    {
        if (hasPreviousMicSample)
        {
            unsigned long gap = sampleTimeUs - lastMicSampleTimeUs;
            maxMicSampleGapUs = max(maxMicSampleGapUs, gap);
        }

        int reading = analogRead(MICROPHONE_PIN);

        minValue = min(minValue, reading);
        maxValue = max(maxValue, reading);

        lastMicSampleTimeUs = sampleTimeUs;
        hasPreviousMicSample = true;
    }

    // Diagnose: Wie groß war der maximale Abstand zwischen Samples?
    unsigned long now = millis();

    // if (now - lastMicDiagnosticTime >= 1000)
    // {
    //     Serial.print("Max. Mikrofon-Sampleabstand: ");
    //     Serial.print(maxMicSampleGapUs);
    //     Serial.println(" us");

    //     maxMicSampleGapUs = 0;
    //     lastMicDiagnosticTime = now;
    // }

    // Alle 100 ms die Mikrofonamplitude auswerten.
    if (now - windowStart >= 100)
    {
        int amplitude = maxValue - minValue;

        if (amplitude > CLAP_THRESHOLD && !clapNow)
        {
            clapNow = true;
            clapCount++;
            lastClapTime = now;

            Serial.printf("Klatscher Nr. %d erkannt!\n", clapCount);
        }

        // Erst wieder einen Klatscher zulassen,
        // wenn die Amplitude unter die Schwelle fällt.
        if (amplitude <= CLAP_THRESHOLD)
        {
            clapNow = false;
        }

        // Klatscherfolge abschließen, wenn 400 ms Ruhe vergangen sind.
        if (clapCount > 0 &&
            now - lastClapTime > CLAP_INTERVAL)
        {
            switch (clapCount)
            {
                case 1:
                    Serial.println("Einfachklatscher bestaetigt!");

                    if (tftDisplay.getCurrentPage() == Screen::TEMPERATURE_CHART)
                    {
                        Serial.println("Chart: Zeitfenster wechseln");
                        nextDisplayHistory();
                        tftDisplay.drawCurrentPage();
                    }
                    else if (tftDisplay.getCurrentPage() == Screen::BLACK_SCREEN)
                    {
                        Serial.println("Display wird aufgeweckt!");

                        tftDisplay.turnOn();
                    }
                    break;

                case 2:
                    Serial.println("Doppelklatscher bestaetigt!");
                    break;

                case 3:
                    Serial.println("Dreifachklatscher bestaetigt!");
                    break;
                
                case 4:
                    Serial.println("Vierfachklatscher bestaetigt!");
                    break;
                
                case 5:
                    Serial.println("Fünffachklatscher bestaetigt!");

                    if (tftDisplay.getCurrentPage() == Screen::BLACK_SCREEN)
                    {
                        tftDisplay.turnOn();
                        tftDisplay.setCurrentPage(Screen::TEMPERATURE);
                        tftDisplay.update();
                    }
                    else
                    {
                        tftDisplay.nextPage();
                    }
                    break;
                    
                default:
                    Serial.println("Zu viele Klatscher erkannt!");
                    break;
            }

            clapCount = 0;
            lastInteractionTime = millis();
        }

        // Neues Messfenster beginnen.
        minValue = 4095;
        maxValue = 0;
        windowStart = now;
    }


    // ==============================================
    // 2. Taster abfragen
    // ==============================================

    if (button.isPressed())
    {
        Serial.println("Button pressed, switching page");
        lastInteractionTime = millis();

        if (tftDisplay.getCurrentPage() == Screen::BLACK_SCREEN)
        {
            tftDisplay.turnOn();
            tftDisplay.setCurrentPage(Screen::TEMPERATURE);
            tftDisplay.update();
        }
        else
        {
            tftDisplay.nextPage();
        }
    }

    // ==============================================
    // 3. Sensor-Messreihe durchführen
    // ==============================================

    static bool collectingSamples = false;
    static unsigned long lastSamplePairTime = 0;

    static int samplePairCount = 0;
    static float uccMillivoltSum = 0.0f;
    static int ntcMillivoltSum = 0;

    static int averageCount = 0;
    static bool firstMeasurementSet = false;

    now = millis();

    // Eine neue Messreihe starten, wenn das Intervall abgelaufen ist.
    if (!collectingSamples && now - lastSensorTime >= SENSOR_INTERVAL)
    {
        lastSensorTime += SENSOR_INTERVAL;
        if (now - lastSensorTime >= SENSOR_INTERVAL)
        {
            lastSensorTime = now;
        }

        collectingSamples = true;

        // Erste Messung sofort ermöglichen.
        lastSamplePairTime = now - SAMPLE_INTERVAL;
    }

    // Während einer Messreihe alle 10 ms ein Messpaar aufnehmen.
    if (collectingSamples && now - lastSamplePairTime >= SAMPLE_INTERVAL)
    {
        // UCC und NTC möglichst unmittelbar nacheinander messen.
        uccMillivoltSum += readBatteryVoltage();
        ntcMillivoltSum += analogReadMilliVolts(34);

        samplePairCount++;
        lastSamplePairTime = millis();

        // Nach 30 Messpaaren Mittelwerte bilden.
        if (samplePairCount >= SENSOR_SAMPLES)
        {
            float averageUccMillivolts =
                uccMillivoltSum / SENSOR_SAMPLES;

            float averageNtcMillivolts =
                static_cast<float>(ntcMillivoltSum) / SENSOR_SAMPLES;

            // Aus den gemittelten Spannungen die Temperatur berechnen.
            float temperature =
                ntc.measure(averageUccMillivolts, averageNtcMillivolts);

              
            if (update_appData(temperature))
            {
                if (tftDisplay.getCurrentPage() == Screen::TEMPERATURE_CHART)
                {
                    tftDisplay.drawCurrentPage();
                }   
            }

            
            if (!firstMeasurementSet)
            {
                tftDisplay.update();
                firstMeasurementSet = true;
            }

            // Anzeige mit EMA aktualisieren.
            if (averageCount++ % 10 == 0)
            {
                if (tftDisplay.getCurrentPage() == Screen::TEMPERATURE)
                {
                    tftDisplay.update();
                }
            }

            // Messreihe zurücksetzen.
            uccMillivoltSum = 0.0f;
            ntcMillivoltSum = 0;
            samplePairCount = 0;
            collectingSamples = false;
        }
    }
}
