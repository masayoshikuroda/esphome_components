#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include "esphome/core/color.h"
#include "esphome/components/display/display_buffer.h"
#include "esphome/components/font/font.h"

struct WasherStyle {
  esphome::Color fg = esphome::Color::WHITE;
  esphome::Color bg = esphome::Color::BLACK;
  esphome::Color accent = esphome::Color(0x38BDF8);   // 稼働中アクセント
  esphome::Color inactive = esphome::Color(0x64748B); // 停止時アクセント
  int angle_deg = 0;
  bool running = false;
};

struct WasherBox_ {
  int x;
  int y;
  int w;
  int h;
};

inline void washer_fill_box_(esphome::display::Display &it, const WasherBox_ &box, esphome::Color color) {
  if (box.w > 0 && box.h > 0) {
    it.filled_rectangle(box.x, box.y, box.w, box.h, color);
  }
}

inline void washer_draw_box_(esphome::display::Display &it, const WasherBox_ &box, const WasherStyle &style) {
  if (box.w <= 0 || box.h <= 0) {
    return;
  }

  washer_fill_box_(it, box, style.bg);

  const int pad = std::max(2, std::min(box.w, box.h) / 12);
  const int bx = box.x + pad;
  const int by = box.y + pad;
  const int bw = std::max(8, box.w - pad * 2);
  const int bh = std::max(8, box.h - pad * 2);

  const esphome::Color state_color = style.running ? style.accent : style.fg;

  // 本体枠と上部操作パネル
  it.rectangle(bx, by, bw, bh, style.fg);
  const int panel_h = std::max(4, bh / 5);
  it.horizontal_line(bx, by + panel_h, bw, style.fg);

  if (bw >= 24 && panel_h >= 6) {
    const int btn_y = by + panel_h / 2;
    const int btn_r = std::max(1, panel_h / 5);
    it.filled_circle(bx + bw / 6, btn_y, btn_r, state_color);
    it.filled_circle(bx + bw / 3, btn_y, btn_r, style.inactive);
  }

  // ドラム（丸窓）
  const int drum_top = by + panel_h + 2;
  const int drum_h = std::max(6, (by + bh - 2) - drum_top);
  const int cx = bx + bw / 2;
  const int cy = drum_top + drum_h / 2;
  const int r = std::max(3, std::min(bw / 2 - 3, drum_h / 2 - 2));

  it.circle(cx, cy, r, style.fg);
  if (r >= 6) {
    it.circle(cx, cy, r - 2, state_color);
  }

  // 回転インジケータ（稼働中のみ角度を進める）
  const int deg = style.running ? (style.angle_deg % 360) : 0;
  const float rad = static_cast<float>(deg) * 3.14159265f / 180.0f;
  const int len = std::max(1, r - 3);
  const int x2 = cx + static_cast<int>(std::cos(rad) * len);
  const int y2 = cy + static_cast<int>(std::sin(rad) * len);
  it.line(cx, cy, x2, y2, state_color);
}

inline void draw_washer(esphome::display::Display &it, const WasherStyle &style = {}) {
  const int w = it.get_width();
  const int h = it.get_height();
  if (w <= 0 || h <= 0) {
    return;
  }

  const int margin = std::max(2, std::min(w, h) / 20);
  WasherBox_ box{margin, margin, std::max(1, w - margin * 2), std::max(1, h - margin * 2)};
  washer_draw_box_(it, box, style);
}

inline void draw_washer_status(esphome::display::Display &it,
                               esphome::font::Font *font,
                               float power_w,
                               bool running,
                               int angle_deg = 0) {
  const int w = it.get_width();
  const int h = it.get_height();
  if (w <= 0 || h <= 0) {
    return;
  }

  const int margin = std::max(2, std::min(w, h) / 24);
  const int gap = std::max(4, std::min(w, h) / 24);

  // 左ペイン 60% / 右ペイン 40%
  const int left_w = (w * 6) / 10;
  const WasherBox_ left_pane{0, 0, left_w, h};
  const WasherBox_ right_pane{left_w, 0, std::max(0, w - left_w), h};

  washer_fill_box_(it, left_pane, esphome::Color::BLACK);
  washer_fill_box_(it, right_pane, esphome::Color::BLACK);

  // 左ペイン中央に洗濯機を配置
  const int l_avail_w = std::max(16, left_pane.w - margin * 2 - gap / 2);
  const int l_avail_h = std::max(16, left_pane.h - margin * 2);
  const int icon_h = std::max(16, std::min(l_avail_h, l_avail_w * 6 / 5));
  const int icon_w = std::max(16, std::min(l_avail_w, icon_h * 4 / 5));
  const int icon_x = left_pane.x + (left_pane.w - icon_w) / 2;
  const int icon_y = left_pane.y + (left_pane.h - icon_h) / 2;

  WasherStyle style;
  style.running = running;
  style.angle_deg = angle_deg;
  washer_draw_box_(it, WasherBox_{icon_x, icon_y, icon_w, icon_h}, style);

  if (font == nullptr || right_pane.w <= 0) {
    return;
  }

  char val_buf[32];
  if (std::isnan(power_w)) {
    std::snprintf(val_buf, sizeof(val_buf), "--- W");
  } else {
    std::snprintf(val_buf, sizeof(val_buf), "%.1f W", power_w);
  }

  int lx1 = 0, ly1 = 0, lw = 0, lh = 0;
  int vx1 = 0, vy1 = 0, vw = 0, vh = 0;
  font->measure("POWER", &lx1, &ly1, &lw, &lh);
  font->measure(val_buf, &vx1, &vy1, &vw, &vh);

  const int line_gap = std::max(2, lh / 4);
  const int block_h = lh + line_gap + vh;
  const int r_center_x = right_pane.x + right_pane.w / 2;
  const int block_top = right_pane.y + std::max(margin, (right_pane.h - block_h) / 2);

  const int label_x = r_center_x - lw / 2 - lx1;
  const int label_y = block_top - ly1;
  const int val_x = r_center_x - vw / 2 - vx1;
  const int val_y = block_top + lh + line_gap - vy1;

  it.print(label_x, label_y, font, esphome::Color(0x94A3B8), "POWER");
  it.print(val_x, val_y, font, esphome::Color::WHITE, val_buf);
}
