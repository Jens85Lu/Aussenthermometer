#include "TFTDisplay.h"
#include "app_data.h"
#include "config.h"

TFTDisplay::TFTDisplay()
    : tft(TFT_CS, TFT_DC, TFT_RST)
{
}

void TFTDisplay::init()
{
    tft.initR(INITR_BLACKTAB);
    tft.setRotation(1);
    tft.fillScreen(ST77XX_BLACK);
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);
}

void TFTDisplay::turnOff()
{
    tft.enableDisplay(false);
    tft.enableSleep(true);
    digitalWrite(TFT_BL, LOW);
}

void TFTDisplay::turnOn()
{

    tft.enableSleep(false);
    delay(150);

    tft.enableDisplay(true);
    delay(100);

    setCurrentPage(Screen::TEMPERATURE);
    update();
    digitalWrite(TFT_BL, HIGH);
    
}

void TFTDisplay::setCurrentPage(Screen page)
{
    currentPage = page;
}

void TFTDisplay::update()
{
    this->temperature = app.temperature;
    drawCurrentPage();
}

Screen TFTDisplay::getCurrentPage() const
{
    return currentPage;
}

void TFTDisplay::drawCurrentPage()
{
    switch (currentPage)
    {
    case Screen::TEMPERATURE:
        drawTemperatureValue();
        break;
    case Screen::TEMPERATURE_CHART:
        drawTemperatureGraph();
        break;
    case Screen::BLACK_SCREEN:
        turnOff();
        break;
    default:
        currentPage = Screen::TEMPERATURE;
        drawTemperatureValue();
        break;
    }
}

void TFTDisplay::nextPage()
{
    switch (currentPage)
    {
    case Screen::TEMPERATURE:
        currentPage = Screen::TEMPERATURE_CHART;
        break;

    case Screen::TEMPERATURE_CHART:
        currentPage = Screen::TEMPERATURE;
        break;
    case Screen::BLACK_SCREEN:
        currentPage = Screen::TEMPERATURE;
        break;
        
    }

    update();
}

void TFTDisplay::drawOverview()
{
    tft.setRotation(0);

    // Hintergrund
    tft.fillScreen(0x10A3);  // dunkles Blau

    // Überschrift
    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(1);
    tft.setCursor(8, 8);
    tft.print("WETTERSTATION");

    // Trennlinie
    tft.drawFastHLine(8, 24, 144, 0x528A);

    // Temperaturbereich
    tft.setTextColor(0xFD20);  // Orange
    tft.setCursor(8, 35);
    tft.print("TEMPERATUR");

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(3);
    tft.setCursor(8, 53);
    tft.print(temperature, 1);

    printTemperatureUnit(ST77XX_WHITE);

    // Trennlinie
    tft.drawFastHLine(8, 91, 144, 0x528A);

    // Bodenfeuchtigkeit
    tft.setTextColor(0x05FF);  // Türkis
    tft.setTextSize(1);
    tft.setCursor(8, 101);
    tft.print("BODENFEUCHTE");

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(3);
    tft.setCursor(8, 119);
    tft.print(soilMoisture, 0);

    tft.print("%");
}



void TFTDisplay::drawTemperatureValue()
{
    constexpr uint16_t BACKGROUND = 0x0861;
    constexpr uint16_t FROST_BLUE = 0x051F;
    constexpr uint16_t WARM_ORANGE = 0xFD20;

    tft.setRotation(1);
    tft.fillScreen(BACKGROUND);

    const float displayTemp = roundf(temperature * 10.0f) / 10.0f;
    const bool frost = displayTemp < 0.0f;
    const float absTemp = fabsf(displayTemp);

    const uint16_t color = frost ? FROST_BLUE : WARM_ORANGE;

    // Überschrift
    tft.setTextColor(color);
    tft.setTextSize(1);

    drawThermometer(7, 9, color);

    if (frost)
    {
        tft.setCursor(25, 19);
        tft.print("AUSSEN");
        tft.setTextSize(2);
        tft.setCursor(67, 15);
        tft.print("FROST");
        drawSnowflake(140, 19, FROST_BLUE);
    }
    else
    {   
        tft.setTextSize(1);
        tft.setCursor(45, 19);
        tft.print("AUSSENTEMPERATUR");
    }
    // Trennlinie
    tft.drawFastHLine(8, 35, 144, 0x528A);

    const int integerPart = static_cast<int>(absTemp);
    const int decimalPart =
        static_cast<int>(roundf(absTemp * 10.0f)) % 10;

    char integerBuffer[8];
    snprintf(integerBuffer, sizeof(integerBuffer), "%d", integerPart);

    // Positionierung
    const int digitWidth = strlen(integerBuffer) * 42;
    const int minusWidth = frost ? 18 : 0;

    const int startX = (160 - digitWidth - minusWidth) / 2 - 12;

    // Kurzes Minuszeichen
    if (frost)
    {
        tft.setTextSize(3);
        tft.setTextColor(color);
        tft.setCursor(startX, 73);
        tft.print("-");
    }

    // Große Ganzzahl
    tft.setTextSize(7);
    tft.setTextColor(color);
    tft.setCursor(startX + minusWidth + 5, 55);
    tft.print(integerBuffer);

    const int x = tft.getCursorX();

    // Nachkommastelle
    tft.setTextSize(3);
    tft.setCursor(x - 9, 83);
    tft.print(".");
    tft.print(decimalPart);

    // Gradzeichen
    printTemperatureUnit(color);
}



void TFTDisplay::printTimeLabel(int minutes)
{
    int hours = minutes / 60;
    int remainingMinutes = minutes % 60;

    if (hours == 0)
    {
        tft.print(minutes);
        tft.print("m");
    }
    else if (hours < 24)
    {
        tft.print(hours);
        tft.print("h");

        if (remainingMinutes > 0)
        {
            tft.print(remainingMinutes);
            tft.print("m");
        }
    }
    else
    {
        int days = hours / 24;
        int remainingHours = hours % 24;

        tft.print(days);
        tft.print("d");

        if (remainingHours > 0)
        {
            tft.print(remainingHours);
            tft.print("h");
        }
    }
}

void TFTDisplay::drawTemperatureGraph()
{
    constexpr int GRAPH_POINTS = 132;

    int count = min(app.validSamples, displayHistoryPoints);

    tft.setRotation(1);
    tft.fillScreen(0x0861);

    if (count < 2)
    {
        tft.setTextSize(2);
        tft.setTextColor(0xFD20);
        tft.setCursor(15, 45);
        tft.print(displayHistoryPoints / 60);
        tft.print("h Diagramm");

        tft.setCursor(15, 75);
        tft.print("Warte: ");
        tft.print(getSecondsUntilTwoHistoryPoints());
        tft.print(" s");

        return;
    }
    else
    {
        // Überschrift
        tft.setTextSize(1);
        tft.setTextColor(0xFD20);

        tft.setCursor(5, 9);
        tft.print("TEMPERATURVERLAUF");

        tft.setTextSize(2);
        tft.setCursor(120, 5);
        printTimeLabel(displayHistoryPoints);
    }

    int oldestIndex =
        (app.historyIndex - count + 1 + HISTORY_SIZE) % HISTORY_SIZE;

    // Temperaturminimum und -maximum
    float minTemp = app.temperatureHistory[oldestIndex];
    float maxTemp = minTemp;

    
    for (int i = 0; i < count; i++)
    {
        int index = (oldestIndex + i) % HISTORY_SIZE;
        float temp = app.temperatureHistory[index];

        if (temp < minTemp)
            minTemp = temp;

        if (temp > maxTemp)
            maxTemp = temp;
    }

    float graphMin = floor(minTemp);
    float graphMax = ceil(maxTemp);

    // Mindestens einen Grad Temperaturbereich sicherstellen
    if (graphMin == graphMax)
    {
        graphMin -= 0.5f;
        graphMax += 0.5f;
    }

    float middleTemp = (graphMin + graphMax) / 2.0f;

    if (fabs(middleTemp - roundf(middleTemp)) > 0.001f)
    {
        graphMax += 1;
        middleTemp = (graphMin + graphMax) / 2.0f;
    }
    

    // Graphbereich auf dem Display
    constexpr int GRAPH_LEFT = 26;
    constexpr int GRAPH_RIGHT = 157;
    constexpr int GRAPH_TOP = 28;
    constexpr int GRAPH_BOTTOM = 108;

    constexpr int GRAPH_WIDTH = GRAPH_RIGHT - GRAPH_LEFT;
    constexpr int GRAPH_HEIGHT = GRAPH_BOTTOM - GRAPH_TOP;

    // Y-Achsenbeschriftung
    tft.setTextSize(2);
    tft.setTextColor(0xFD20);

    tft.setCursor(0, GRAPH_TOP - 3);
    tft.print(graphMax, 0);

    tft.setCursor(0, GRAPH_BOTTOM - 10);
    tft.print(graphMin, 0);

    // Achsen
    tft.drawFastVLine(GRAPH_LEFT, GRAPH_TOP, GRAPH_HEIGHT, 0x7BEF);
    tft.drawFastHLine(GRAPH_LEFT, GRAPH_BOTTOM, GRAPH_WIDTH, 0x7BEF);

    // Drei innere Hilfslinien teilen den Graphbereich in fünf Linien je Achse,
    // einschließlich der beiden Achsen.
    constexpr int GRID_DIVISIONS = 4;
    for (int division = 1; division < GRID_DIVISIONS; division++)
    {
        int gridY = GRAPH_TOP + GRAPH_HEIGHT * division / GRID_DIVISIONS;
        int gridX = GRAPH_LEFT + GRAPH_WIDTH * division / GRID_DIVISIONS;
        tft.drawFastHLine(GRAPH_LEFT, gridY, GRAPH_WIDTH, 0x4208);
        tft.drawFastVLine(gridX, GRAPH_TOP, GRAPH_HEIGHT, 0x4208);
    }

    tft.drawFastHLine(GRAPH_LEFT, GRAPH_TOP, GRAPH_WIDTH, 0x4208);
    tft.drawFastVLine(GRAPH_RIGHT, GRAPH_TOP, GRAPH_HEIGHT, 0x4208);

    int middleY = GRAPH_TOP + GRAPH_HEIGHT / 2;

    // Mittlere Y-Achsenbeschriftung
    if (fabs(middleTemp - roundf(middleTemp)) < 0.001f)
    {
        tft.setCursor(0, middleY - 7);
        tft.print(middleTemp, 0);
    }

    // Tick-Markierungen an der Y-Achse
    tft.drawFastHLine(GRAPH_LEFT - 4, GRAPH_TOP, 4, ST77XX_WHITE);
    tft.drawFastHLine(GRAPH_LEFT - 4, middleY, 4, ST77XX_WHITE);
    tft.drawFastHLine(GRAPH_LEFT - 4, GRAPH_BOTTOM, 4, ST77XX_WHITE);

    // X-Achse
    tft.setTextSize(2);
    tft.setTextColor(0xFC60);

    // Tick-Markierungen
    tft.drawFastVLine(GRAPH_LEFT + GRAPH_WIDTH / 2,
                    GRAPH_BOTTOM - 3, 4, ST77XX_WHITE);

    tft.drawFastVLine(GRAPH_RIGHT,
                    GRAPH_BOTTOM - 3, 4, ST77XX_WHITE);

    // Linke Beschriftung
    tft.setCursor(GRAPH_LEFT - 3, 111);
    printTimeLabel(displayHistoryPoints);

    // Mittlere Beschriftung
    tft.setCursor(GRAPH_LEFT + GRAPH_WIDTH / 2 - 10, 111);
    printTimeLabel(displayHistoryPoints / 2);

    // Rechte Beschriftung
    tft.setCursor(GRAPH_RIGHT - 10, 111);
    printTimeLabel(0);

    // Temperaturkurve zeichnen
    int previousX = 0;
    int previousY = 0;

    int outputPoints = (count < GRAPH_POINTS) ? count : GRAPH_POINTS;

    for (int pixel = 0; pixel < outputPoints; pixel++)
    {
        float temp;

        // Weniger als 132 Werte: jeden Messwert einzeln verwenden
        if (count < GRAPH_POINTS)
        {
            int index = (oldestIndex + pixel) % HISTORY_SIZE;
            temp = app.temperatureHistory[index];
        }
        else
        {
            // Mehr als 132 Werte: Resampling durch Mittelwertbildung
            int start = pixel * count / GRAPH_POINTS;
            int end = (pixel + 1) * count / GRAPH_POINTS;

            float sum = 0.0f;

            for (int i = start; i < end; i++)
            {
                int index = (oldestIndex + i) % HISTORY_SIZE;
                sum += app.temperatureHistory[index];
            }

            temp = sum / (end - start);
        }

        // Position innerhalb des Zeitfensters
        int historyPosition = pixel * (count - 1) / (outputPoints - 1);

        int x = GRAPH_RIGHT -
                (count - 1 - historyPosition) *
                GRAPH_WIDTH / (displayHistoryPoints - 1);

        // Y: Temperatur auf Displaykoordinaten abbilden
        int y = GRAPH_BOTTOM -
                GRAPH_HEIGHT * (temp - graphMin) /
                (graphMax - graphMin);

        if (pixel > 0)
        {
            drawThickLine(previousX, previousY, x, y, ST77XX_GREEN);
        }

        previousX = x;
        previousY = y;
    }
}

void TFTDisplay::printTemperatureUnit(uint16_t color)
{
    int x = tft.getCursorX();
    int y = tft.getCursorY();

    // Gradzeichen
    tft.drawCircle(x + 3, y + 3, 3, color);

    // C daneben
    tft.setCursor(x + 11, y);
    tft.setTextColor(color);
    //tft.print("C");
}

void TFTDisplay::drawSnowflake(int x, int y, uint16_t color)
{
    constexpr float PI_F = 3.14159265f;
    constexpr float ARM_LENGTH = 12.0f;
    constexpr float BRANCH_LENGTH = 4.5f;
    constexpr float BRANCH_POSITION = 0.6f;

    // Sechs gleichmäßig verteilte Arme
    for (int i = 0; i < 6; i++)
    {
        float angle = i * PI_F / 3.0f;

        float dx = cosf(angle);
        float dy = sinf(angle);

        // Hauptarm
        int endX = x + lroundf(ARM_LENGTH * dx);
        int endY = y + lroundf(ARM_LENGTH * dy);

        tft.drawLine(x, y, endX, endY, color);

        // Eine symmetrische Verzweigung pro Arm
        int baseX = x + lroundf(ARM_LENGTH * BRANCH_POSITION * dx);
        int baseY = y + lroundf(ARM_LENGTH * BRANCH_POSITION * dy);

        for (int side : {-1, 1})
        {
            float branchAngle = angle + side * PI_F / 4.0f;

            int branchX = baseX +
                lroundf(BRANCH_LENGTH * cosf(branchAngle));

            int branchY = baseY +
                lroundf(BRANCH_LENGTH * sinf(branchAngle));

            tft.drawLine(baseX, baseY, branchX, branchY, color);
        }
    }

    // Mittelpunkt
    tft.fillCircle(x, y, 2, color);
}


void TFTDisplay::drawThermometer(int x, int y, uint16_t color)
{
    // Thermometer-Röhre
    tft.drawRoundRect(x + 4, y, 7, 17, 3, color);

    // Flüssigkeitssäule
    tft.drawFastVLine(x + 7, y + 7, 9, color);

    // Thermometer-Kugel
    tft.drawCircle(x + 7, y + 18, 4, color);
    tft.fillCircle(x + 7, y + 18, 2, color);
}

void TFTDisplay::drawThickLine(int x1, int y1, int x2, int y2, uint16_t color)
{
    tft.drawLine(x1, y1 - 1, x2, y2 - 1, color);
    tft.drawLine(x1, y1,     x2, y2,     color);
    tft.drawLine(x1, y1 + 1, x2, y2 + 1, color);
}

