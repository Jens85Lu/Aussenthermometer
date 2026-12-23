#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

static constexpr int TFT_BL = 25;

enum class Screen
{
    TEMPERATURE,
    TEMPERATURE_CHART,
    BLACK_SCREEN
};

class TFTDisplay
{
public:
    TFTDisplay();
    void init();
    void turnOff();
    void turnOn();
    void update();
    void nextPage();
    void previousPage();
    void drawCurrentPage();
    void setCurrentPage(Screen page);
    Screen getCurrentPage() const;

private:
    // Zustand
    Screen currentPage = Screen::TEMPERATURE;
    float temperature = 0.0f;
    float tempHistory= 0.0f;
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

    void printTimeLabel(int minutes);

    void drawThickLine(int x1, int y1, int x2, int y2, uint16_t color);
    

    void drawThermometer(int x, int y, uint16_t color);
    void drawSnowflake(int x, int y, uint16_t color);
};