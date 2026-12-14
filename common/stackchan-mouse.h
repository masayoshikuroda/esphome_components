#pragma once

#include <algorithm>

template<typename LevelSensor>

inline int calc_mouse_open_ratio(LevelSensor *level_sensor, float max_level, float min_level) {
  if (level_sensor == nullptr || !level_sensor->has_state())
    return 0;

  const float range = max_level - min_level;
  if (range <= 0.0f)
    return 0;

  float level = std::clamp(level_sensor->state, min_level, max_level);
  return static_cast<int>((level - min_level) / range * 100.0f);
}