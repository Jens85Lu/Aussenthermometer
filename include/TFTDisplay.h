#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

enum class Screen
{
    TEMPERATURE,
    TEMPERATURE_CHART,
};

class TFTDisplay
{
public:
    TFTDisplay();
    void init();
    void setMeasurements(float temperature, float soilMoisture);
    void nextPage();
    void previousPage();
    void drawCurrentPage();
    void setCurrentPage(Screen page);

private:
    // Zustand
    Screen currentPage = Screen::TEMPERATURE;
    float temperature = 0.0f;
    float soilMoisture = 0.0f;

    // Hardware-Konfiguration
    static constexpr int TFT_CS = 5;
    static constexpr int TFT_RST = 4;
    static constexpr int TFT_DC = 16;

    Adafruit_ST7735 tft;

    // Zeichenfunktionen
    void drawOverview();
    void drawTemperatureValue();
    void drawTemperatureGraph();
    
    void printTemperatureUnit(uint16_t color);
};