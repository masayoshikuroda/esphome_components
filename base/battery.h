#pragma once

#include <cmath>
#include <cstddef>

inline float calc_battery_level(float value, float factor) {
  if (std::isnan(value)) {
    return NAN;
  }

  const float v = value * factor;

  struct Point {
    float v;
    float p;
  };
  static constexpr Point kCurve[] = {
      {4.20f, 100.0f},
      {4.05f,  85.0f},
      {3.90f,  65.0f},
      {3.80f,  40.0f},
      {3.70f,  15.0f},
      {3.50f,   5.0f},
      {3.30f,   0.0f},
  };
  constexpr size_t kN = sizeof(kCurve) / sizeof(kCurve[0]);

  if (v >= kCurve[0].v) return 100.0f;
  if (v <= kCurve[kN - 1].v) return 0.0f;

  for (size_t i = 0; i < kN - 1; i++) {
    if (v <= kCurve[i].v && v >= kCurve[i + 1].v) {
      const float dv = kCurve[i].v - kCurve[i + 1].v;
      const float dp = kCurve[i].p - kCurve[i + 1].p;
      return kCurve[i + 1].p + ((v - kCurve[i + 1].v) / dv) * dp;
    }
  }
  return 0.0f;
}

template<typename VoltageSensor>
inline float calc_battery_level(VoltageSensor *voltage_sensor, float factor) {
  if (voltage_sensor == nullptr || !voltage_sensor->has_state()) {
    return NAN;
  }

  return calc_battery_level(voltage_sensor->state, factor);
}