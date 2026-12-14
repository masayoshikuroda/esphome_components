#pragma once

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

template<typename AccelSensor>
inline float calc_pitch(AccelSensor *accel_x, AccelSensor *accel_y, AccelSensor *accel_z) {
  if (accel_x == nullptr || accel_y == nullptr || accel_z == nullptr ||
      !accel_x->has_state() || !accel_y->has_state() || !accel_z->has_state()) {
    return 0.0f;
  }

  const float ax = accel_x->state;
  const float ay = accel_y->state;
  const float az = accel_z->state;
  const float radians = std::atan2(-ax, std::sqrt(ay * ay + az * az));
  return radians * 180.0f / static_cast<float>(M_PI);
}

template<typename AccelSensor>
inline float calc_roll(AccelSensor *accel_x, AccelSensor *accel_y, AccelSensor *accel_z) {
  if (accel_x == nullptr || accel_y == nullptr || accel_z == nullptr ||
      !accel_x->has_state() || !accel_y->has_state() || !accel_z->has_state()) {
    return 0.0f;
  }

  const float ax = accel_x->state;
  const float ay = accel_y->state;
  const float az = accel_z->state;
  const float radians = std::atan2(ay, std::sqrt(ax * ax + az * az));
  return radians * 180.0f / static_cast<float>(M_PI);
}
