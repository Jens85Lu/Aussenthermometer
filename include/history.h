#pragma once
#include "app_data.h"

constexpr int HISTORY_AVERAGE_COUNT = 30; // set 660 for 24 h window (660s = 11 min)

void history_update(float temperature);
