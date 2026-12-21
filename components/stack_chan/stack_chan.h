#pragma once
#include <cstdint>
#include <utility>
#include <vector>
#include "esphome/core/color.h"
#include "esphome/core/component.h"

namespace esphome {

// forward declare Display
namespace display {
class Display;
class BaseFont;
}  // namespace display

namespace stack_chan {
    enum FaceExpression { Neutral, Angry, Sleepy, Happy, Sad, Doubt, WinkLeft, WinkRight };
    enum MouthOpenType { Symmetric, UpperOnly, LowerOnly };

    class StackChan;

    class StackChan : public Component {
        public:
            void setup() override;
            float get_setup_priority() const override { return setup_priority::PROCESSOR; }
            void dump_config() override;


            void draw(display::Display& buff);

            void set_back_color(Color v) { back_color_ = v; }
            Color get_back_color() const { return back_color_; }
            void set_fore_color(Color v) { fore_color_ = v; }
            Color get_fore_color() const { return fore_color_; }
            void set_face_offset_x(int v) { face_offset_x_ = v; }
            int get_face_offset_x() const { return face_offset_x_; }
            void set_face_offset_y(int v) { face_offset_y_ = v; }
            int get_face_offset_y() const { return face_offset_y_; }
            void set_face_shake_duration(int v) { face_shake_duration_ = v; }
            int get_face_shake_duration() const { return face_shake_duration_; }
            void set_face_respiratory_rate(int v) { face_respiratory_rate_ = v; }
            int get_face_respiratory_rate() const { return face_respiratory_rate_; }
            void set_face_shake_x(int v) { face_shake_x_ = v; }
            int get_face_shake_x() const { return face_shake_x_; }
            void set_face_shake_y(int v) { face_shake_y_ = v; }
            int get_face_shake_y() const { return face_shake_y_; }
            void set_face_expression(FaceExpression v) { face_expression_ = v; }
            FaceExpression get_face_expression() const { return face_expression_; }
            void set_eye_offset_x(int v) { eye_offset_x_ = v; }
            int get_eye_offset_x() const { return eye_offset_x_; }
            void set_eye_offset_y(int v) { eye_offset_y_ = v; }
            int get_eye_offset_y() const { return eye_offset_y_; }
            void set_eye_radius(float v) { eye_radius_ = v; }
            float get_eye_radius() const { return eye_radius_; }
            void set_eye_thickness(float v) { eye_thickness_ = v; }
            float get_eye_thickness() const { return eye_thickness_; }
            void set_eye_blink_interval(int v) { eye_blink_interval_ = v; }
            int get_eye_blink_interval() const { return eye_blink_interval_; }
            void set_eye_blink_duration(int v) { eye_blink_duration_ = v; }
            int get_eye_blink_duration() const { return eye_blink_duration_; }
            void set_mouth_offset_y(int v) { mouth_offset_y_ = v; }
            int get_mouth_offset_y() const { return mouth_offset_y_; }
            void set_mouth_width(int v) { mouth_width_ = v; }
            int get_mouth_width() const { return mouth_width_; }
            void set_mouth_thickness(float v) { mouth_thickness_ = v; }
            float get_mouth_thickness() const { return mouth_thickness_; }
            void set_mouth_open_ratio(int v) { mouth_open_ratio_ = v; }
            int get_mouth_open_ratio() const { return mouth_open_ratio_; }
            void set_mouth_open_type(MouthOpenType type) { mouth_open_type_ = type; }
            MouthOpenType get_mouth_open_type() { return mouth_open_type_; }

        protected:
            Color back_color_ = Color::BLACK;
            Color fore_color_ = Color::WHITE;
            int face_offset_x_ = 0;
            int face_offset_y_ = 0;
            int face_shake_duration_ = 10;
            int face_respiratory_rate_ = 12;
            int face_shake_x_ = 6;
            int face_shake_y_ = 4;
            FaceExpression face_expression_ = FaceExpression::Neutral;
            int eye_offset_x_ = 30;
            int eye_offset_y_ = 12;
            float eye_radius_ = 3.2f;
            float eye_thickness_ = 2.0f;
            int eye_blink_interval_ = 5;
            int eye_blink_duration_ = 120;
            int mouth_offset_y_ = 15;
            int mouth_width_ = 30;
            float mouth_thickness_ = 2.0f;
            int mouth_open_ratio_ = 0;
            MouthOpenType mouth_open_type_ = MouthOpenType::Symmetric;

        private:
            uint32_t blink_end_ = 0;
            uint32_t next_blink_ = 0;
            uint32_t idle_start_millis_ = 0;
            bool blinking_ = false;
            bool was_idle_ = false;
    };

}  // namespace graph
}  // namespace esphome