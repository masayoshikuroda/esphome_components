#pragma once
#include <cmath>
#include <algorithm>
#include "esphome/components/display/display.h"
#include "esphome/core/color.h"
#include "esphome/core/time.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// 1つの目盛り（60分割・1目盛り6度基準）を描画:
// tick_index  : 0..59（0が12時方向、15が3時方向）
// color       : 目盛りの色
// thickness   : 線の太さ（1以上）
// inner_offset: 外周半径からの内側オフセット（px）
// outer_offset: 外周半径からの外側オフセット（px）
inline void draw_tick(esphome::display::Display &it,
                      int cx, int cy, int outer_radius,
                      int tick_index, Color color, int thickness = 1,
                      int inner_offset = 14, int outer_offset = 4) {
  const int t_max = std::max(1, thickness);
  const float angle = (static_cast<float>(tick_index) * 6.0f - 90.0f) *
                      static_cast<float>(M_PI / 180.0);
  const float cos_a = std::cos(angle);
  const float sin_a = std::sin(angle);
  const float nx = -sin_a;
  const float ny = cos_a;

  const int r_outer = outer_radius - outer_offset;
  const int r_inner = outer_radius - inner_offset;

  const float bx1 = static_cast<float>(cx) + cos_a * static_cast<float>(r_inner);
  const float by1 = static_cast<float>(cy) + sin_a * static_cast<float>(r_inner);
  const float bx2 = static_cast<float>(cx) + cos_a * static_cast<float>(r_outer);
  const float by2 = static_cast<float>(cy) + sin_a * static_cast<float>(r_outer);

  for (int k = 0; k < t_max; k++) {
    const float offset = static_cast<float>(k) - (static_cast<float>(t_max - 1) * 0.5f);
    const int x1 = static_cast<int>(std::lround(bx1 + nx * offset));
    const int y1 = static_cast<int>(std::lround(by1 + ny * offset));
    const int x2 = static_cast<int>(std::lround(bx2 + nx * offset));
    const int y2 = static_cast<int>(std::lround(by2 + ny * offset));
    it.line(x1, y1, x2, y2, color);
  }
}

// 1つの目盛り位置（60分割・1目盛り6度基準）にラベル文字列を描画:
// tick_index   : 0..59（0が12時方向、15が3時方向）
// label        : 表示する文字列（例: "12", "3", "6", "9"）
// font         : 使用するフォント（例: id(font_40)）
// color        : 文字色
// radius_offset: outer_radius からの内側オフセット（px。例: 42 で文字盤内側へ配置）
// align        : 揃え位置（デフォルトは中央揃え）
inline void draw_tick_label(esphome::display::Display &it,
                            int cx, int cy, int outer_radius,
                            int tick_index, const char *label,
                            esphome::display::BaseFont *font, Color color,
                            int radius_offset = 42,
                            esphome::display::TextAlign align = esphome::display::TextAlign::CENTER) {
  if (label == nullptr || font == nullptr) return;
  const float angle = (static_cast<float>(tick_index) * 6.0f - 90.0f) *
                      static_cast<float>(M_PI / 180.0);
  const float r = static_cast<float>(outer_radius - radius_offset);
  const int x = static_cast<int>(std::lround(static_cast<float>(cx) + std::cos(angle) * r));
  const int y = static_cast<int>(std::lround(static_cast<float>(cy) + std::sin(angle) * r));
  it.print(x, y, font, color, align, label);
}

// 針描画:
// seconds_value: 12時基準の経過秒数
// period_sec   : 1周（360度）に要する秒数（秒針=60.0f、分針=3600.0f、時針=43200.0f）
// length       : 中心からの針の長さ（px）
// color        : 針の色
// thickness    : 針の太さ（1以上）
// tail_length  : 中心から逆側（尻尾側）へ伸ばす長さ（px）
inline void draw_hand(esphome::display::Display &it,
                      int cx, int cy,
                      float seconds_value, float period_sec,
                      int length, Color color, int thickness = 2,
                      int tail_length = 0) {
  if (period_sec <= 0.0f) return;
  const int t_max = std::max(1, thickness);
  const float angle = ((seconds_value / period_sec) * 360.0f - 90.0f) *
                      static_cast<float>(M_PI / 180.0);

  const float cos_a = std::cos(angle);
  const float sin_a = std::sin(angle);
  const float nx = -sin_a;
  const float ny = cos_a;

  const float bx1 = static_cast<float>(cx) + cos_a * (-static_cast<float>(tail_length));
  const float by1 = static_cast<float>(cy) + sin_a * (-static_cast<float>(tail_length));
  const float bx2 = static_cast<float>(cx) + cos_a * static_cast<float>(length);
  const float by2 = static_cast<float>(cy) + sin_a * static_cast<float>(length);

  for (int k = 0; k < t_max; k++) {
    const float offset = static_cast<float>(k) - (static_cast<float>(t_max - 1) * 0.5f);
    const int x1 = static_cast<int>(std::lround(bx1 + nx * offset));
    const int y1 = static_cast<int>(std::lround(by1 + ny * offset));
    const int x2 = static_cast<int>(std::lround(bx2 + nx * offset));
    const int y2 = static_cast<int>(std::lround(by2 + ny * offset));
    it.line(x1, y1, x2, y2, color);
  }
}

inline void draw_analog_clock(esphome::display::Display &it, esphome::ESPTime now, esphome::display::BaseFont *font) {
  const int cx = it.get_width() / 2;
  const int cy = it.get_height() / 2;
  const int radius = std::min(cx, cy) - 8;

  it.filled_circle(cx, cy, radius, Color::WHITE);
//  it.circle(cx, cy, radius, Color(0x404040));

  const int outer_offset  = radius / 30;
  for (int i = 0; i < 60; i++) {
      const int minute_inner_offset = radius / 12;
      draw_tick(it, cx, cy, radius, i, Color::BLACK, 1, minute_inner_offset, outer_offset);
    
    if (i % 5 == 0) {
      const int hour_inner_offset = radius / 6;
      draw_tick(it, cx, cy, radius, i, Color::BLACK, 3, hour_inner_offset, outer_offset);
    }
  }
  
  // 目盛りラベル表示
  const int radius_offset  = 0.3 * radius ;
  for (int hour = 1; hour <= 12; hour++) {
    char tick_label[4];
    std::snprintf(tick_label, sizeof(tick_label), "%d", hour);
    const int tick_index = hour * 5;
    draw_tick_label(it, cx, cy, radius, tick_index, tick_label, font, Color::BLACK, radius_offset);
  }

  if (!now.is_valid()) {
    it.print(cx, cy, font, Color::WHITE, TextAlign::CENTER, "SYNCING...");
    return;
  }

  // 経過秒数（12時基準）
  const float sec_total  = static_cast<float>(now.second);
  const float min_total  = static_cast<float>(now.minute) * 60.0f + sec_total;
  const float hour_total = static_cast<float>(now.hour % 12) * 3600.0f + min_total;

  // Clock hands
  draw_hand(it, cx, cy, hour_total, 43200.0f, static_cast<int>(radius * 0.50f), Color::BLACK, 5, 10);
  draw_hand(it, cx, cy, min_total,   3600.0f, static_cast<int>(radius * 0.72f), Color::BLACK, 3, 14);
  draw_hand(it, cx, cy, sec_total,     60.0f, static_cast<int>(radius * 0.82f), Color(0xFF4500), 2, 18);

  // Center cap
  it.filled_circle(cx, cy, 10, Color::BLACK);
}

inline void draw_digital_clock(esphome::display::Display &it, esphome::ESPTime now, esphome::display::BaseFont *font) {
  const int cx = it.get_width() / 2;
  const int cy = it.get_height() / 2;
  if (!now.is_valid()) {
    it.print(cx, cy, font, Color::WHITE, TextAlign::CENTER, "SYNCING...");
    return;
  }
          
  it.strftime(cx, cy, font, Color::BLACK, TextAlign::BOTTOM_CENTER, "%Y-%m-%d", now);
  it.strftime(cx, cy, font, Color::BLACK, TextAlign::TOP_CENTER,    "%H:%M:%S", now);
}
