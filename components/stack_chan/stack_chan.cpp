#include "stack_chan.h"
#include "esphome/components/display/display.h"
#include "esphome/core/color.h"
#include "esphome/core/log.h"
#include "esphome/core/hal.h"
#include <algorithm>
#include <stdlib.h>

namespace esphome {
namespace stack_chan {

using namespace display;

static const char *const TAG = "stack_chan";

void StackChan::setup() {
    ESP_LOGCONFIG(TAG, "setup() called");
    srandom(millis());
}

void StackChan::dump_config() {
    ESP_LOGCONFIG(TAG, "dump_config() called");
}

void StackChan::draw(Display &it) {
    int w = it.get_width();
    int h = it.get_height();

    bool idle = mouth_open_ratio_ < 1;
    uint32_t now = millis();

    if (idle && !was_idle_) {
        idle_start_millis_ = now;
    }
    was_idle_ = idle;

    // ===== Face Shake =====
    float fx = 0;
    float fy = 0;
    if (idle) {
        float elapsed = (now - idle_start_millis_) / 1000.0;
        float tx = elapsed / face_shake_duration_;
        float ty = elapsed / (60.0 / face_respiratory_rate_);
        fx = sin(tx * 2*M_PI) * w * face_shake_x_/100.0;
        fy = sin(ty * 2*M_PI) * h * face_shake_y_/100.0;
    }

    // ===== Eye Blink =====
    if (idle) {
        // 瞬き開始
        if (!blinking_ && now >= next_blink_) {
            blinking_ = true;
            blink_end_ = now + eye_blink_duration_;   // 閉じている時間
        }
        // 瞬き終了
        if (blinking_ && now >= blink_end_) {
            blinking_ = false;
            long r = random() % 1000;  // 0–999
            next_blink_ = now + 2 * eye_blink_interval_ * r;
        }
    } else {
        blinking_ = false;
    }

    // ===== Face Position =====
    int cx = w / 2 + w * face_offset_x_/100 + (int)fx;
    int cy = h / 2 + h * face_offset_y_/100 + (int)fy;

    // ===== Eye Position =====
    int eye_y  = cy - h * eye_offset_y_/100;
    int eye_dx = w * eye_offset_x_/100;
    int eye_r  = w * eye_radius_/100;
    int eye_t  = std::max(1, (int)(h * eye_thickness_/100));
          
    int sleepy_eye_r = (int)(1.5 * eye_r);
    int angry_eye_r  = (int)(1.5 * eye_r);
    int sad_eye_r    = (int)(1.5 * eye_r);
    int happy_eye_r  = (int)(1.5 * eye_r);
    int doubt_eye_r  = (int)(1.5 * eye_r);

    // ===== Mouse Position =====
    int mouth_y = cy + h * mouth_offset_y_/100;
    int mouth_w = std::max(1, (int)(w * mouth_width_/100));
    int mouth_t = std::max(1, (int)(h * mouth_thickness_/100));

    // Draw Eyes
    switch (face_expression_) {
    case FaceExpression::Sleepy:
        it.filled_rectangle(cx - eye_dx - sleepy_eye_r, eye_y, 2*sleepy_eye_r, eye_t, fore_color_);
        it.filled_rectangle(cx + eye_dx - sleepy_eye_r, eye_y, 2*sleepy_eye_r, eye_t, fore_color_);
        break;
    case FaceExpression::Angry:
        it.filled_circle(cx - eye_dx, eye_y, angry_eye_r, fore_color_);
        it.filled_circle(cx + eye_dx, eye_y, angry_eye_r, fore_color_);
        for (int i=0; i <= 3*eye_r; i++) {
            it.line(cx - eye_dx - angry_eye_r, eye_y - eye_r - i, cx - eye_dx + angry_eye_r, eye_y + eye_r - i, back_color_);
            it.line(cx + eye_dx - angry_eye_r, eye_y + eye_r - i, cx + eye_dx + angry_eye_r, eye_y - eye_r - i, back_color_);
        }
        break;
    case FaceExpression::Sad:
        it.filled_circle(cx - eye_dx, eye_y, sad_eye_r, fore_color_);
        it.filled_circle(cx + eye_dx, eye_y, sad_eye_r, fore_color_);
        for (int i=0; i <= 3*eye_r; i++) {
            it.line(cx - eye_dx + sad_eye_r, eye_y - eye_r - i, cx - eye_dx - sad_eye_r, eye_y + eye_r - i, back_color_);
            it.line(cx + eye_dx - sad_eye_r, eye_y - eye_r - i, cx + eye_dx + sad_eye_r, eye_y + eye_r - i, back_color_);
        }
        break;
    case FaceExpression::Happy:
        it.filled_circle(cx - eye_dx, eye_y, happy_eye_r, fore_color_);
        it.filled_circle(cx + eye_dx, eye_y, happy_eye_r, fore_color_);
        it.filled_circle(cx - eye_dx, eye_y, happy_eye_r - 2, back_color_);
        it.filled_circle(cx + eye_dx, eye_y, happy_eye_r - 2, back_color_);
        it.filled_rectangle(cx - eye_dx - happy_eye_r, eye_y + eye_t, 2*happy_eye_r + eye_t, happy_eye_r, back_color_);
        it.filled_rectangle(cx + eye_dx - happy_eye_r, eye_y + eye_t, 2*happy_eye_r + eye_t, happy_eye_r, back_color_);
        break;
    case FaceExpression::Doubt:
        it.filled_circle(cx - eye_dx, eye_y, doubt_eye_r, fore_color_);
        it.filled_circle(cx + eye_dx, eye_y, doubt_eye_r, fore_color_);
        it.filled_rectangle(cx - eye_dx - doubt_eye_r, eye_y - doubt_eye_r, 2*doubt_eye_r + 1, doubt_eye_r, back_color_);
        it.filled_rectangle(cx + eye_dx - doubt_eye_r, eye_y - doubt_eye_r, 2*doubt_eye_r + 1, doubt_eye_r, back_color_);
        break;
    case FaceExpression::WinkLeft:
        it.filled_circle(cx - eye_dx, eye_y, eye_r, fore_color_);
        it.filled_rectangle(cx + eye_dx - sleepy_eye_r, eye_y, 2*sleepy_eye_r, eye_t, fore_color_);
        break;
    case FaceExpression::WinkRight:
        it.filled_rectangle(cx - eye_dx - sleepy_eye_r, eye_y, 2*sleepy_eye_r, eye_t, fore_color_);
        it.filled_circle(cx + eye_dx, eye_y, eye_r, fore_color_);
        break;
    default:
        if (!blinking_) {
            it.filled_circle(cx - eye_dx, eye_y, eye_r, fore_color_);
            it.filled_circle(cx + eye_dx, eye_y, eye_r, fore_color_);
        } else {
            int lw = std::max(2, eye_r / 2);
            it.filled_rectangle(cx - eye_dx - eye_r, eye_y - lw / 2, eye_r * 2,lw, fore_color_);
            it.filled_rectangle(cx + eye_dx - eye_r, eye_y - lw / 2, eye_r * 2,lw, fore_color_);          
        }
    }

    // Draw Mouse
    float mor = (std::abs(mouth_open_ratio_) % 100)/ 100.0;
    int open_h = mouth_t + h * mor;
    int open_w = mouth_t + mouth_w * (1.0 - mor);
    if (mouth_open_type_ == MouthOpenType::UpperOnly) {
        it.filled_rectangle(cx - open_w/2, mouth_y - open_h  , open_w, open_h, fore_color_);
    } else if (mouth_open_type_ == MouthOpenType::LowerOnly) {
        it.filled_rectangle(cx - open_w/2, mouth_y           , open_w, open_h, fore_color_);
    } else {
        it.filled_rectangle(cx - open_w/2, mouth_y - open_h/2, open_w, open_h, fore_color_);
    }
}

}  // namespace graph
}  // namespace esphome