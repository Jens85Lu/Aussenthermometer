#pragma once

constexpr int SENSOR_INTERVAL = 1000;  // ms
constexpr int EMA_TAU = 5000;          // ms


constexpr int HISTORY_AVERAGE_COUNT = 60; // 60s = 1 Minute pro Historypunkt
constexpr int HISTORY_SIZE = 1440;       // gespeicherte Minuten im History Puffer

constexpr int DISPLAY_HISTORY_POINTS = 360; // angezeigte Minuten auf dem Display