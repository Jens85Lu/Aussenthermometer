#pragma once

constexpr int SENSOR_INTERVAL = 1000;  // ms
constexpr int EMA_TAU = 5000;          // ms


constexpr int HISTORY_AVERAGE_COUNT = 60; // 60s = 1 Minute pro Historypunkt
constexpr int HISTORY_SIZE = 4 * 24 * 60;

// Verfügbare Zeitfenster
constexpr int DISPLAY_HISTORY_1H = 60;
constexpr int DISPLAY_HISTORY_6H = 360;
constexpr int DISPLAY_HISTORY_24H = 1440;
constexpr int DISPLAY_HISTORY_4D = 5760;

