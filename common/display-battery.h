#pragma once

#include <cmath>

#include "esphome/components/display/display.h"
#include "esphome/core/color.h"

template<typename BatterySensor>
inline void draw_battery_page(esphome::display::Display &it,
                              BatterySensor *battery_sensor,
                              esphome::display::BaseFont *font,
                              esphome::Color color_white,
                              esphome::Color color_black,
                              esphome::Color color_green,
                              esphome::Color color_red,
                              esphome::Color color_orange) {
  const int cx = it.get_width() / 2;
  const int cy = it.get_height() / 2;

  it.fill(color_white);
  if (!battery_sensor->has_state()) {
    it.print(cx, cy, font, color_black, esphome::display::TextAlign::CENTER, "Unavailable.");
    return;
  }
  if (std::isnan(battery_sensor->state)) {
    it.print(cx, cy, font, color_black, esphome::display::TextAlign::CENTER, "Invalid.");
    return;
  }

  const float pct = battery_sensor->state;
  esphome::Color batt_color = color_green;
  if (pct <= 15.0f) {
    batt_color = color_red;
  } else if (pct <= 30.0f) {
    batt_color = color_orange;
  }
  it.fill(batt_color);

  it.printf(cx, cy + 112, font, color_white, esphome::display::TextAlign::TOP_CENTER, "%.0f%%", pct);
}
