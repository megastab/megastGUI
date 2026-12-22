#include "megastgui.hpp"
#include <algorithm>
#include <cmath>

namespace megastgui {

float get_ui_scale() {
    return std::min(GetScreenWidth() / 800.0f, GetScreenHeight() / 450.0f);
}

void button::rebuild_points() {
    const float scale = get_ui_scale();
    const int font_size = std::max(1, static_cast<int>(std::round(30.0f * scale)));
    const float text_width = static_cast<float>(MeasureText(label_.c_str(), font_size));
    const float base_width = std::max(150.0f * scale, text_width + 50.0f * scale);
    const float top_width = (style_.shape == button_shapes::rectangle)
                                ? base_width
                                : base_width + 100.0f * scale;
    const float x = x_ * scale;
    const float y = y_ * scale;
    const float height = 50.0f * scale;

    // Two triangles form the shape based on button shape.
    points_[0] = {x, y};
    points_[1] = {x, y + height};
    points_[2] = {x + top_width, y};
    points_[3] = {x + base_width, y + height};
}

button::button(button_key, float start_x, float start_y, std::string text,
               button_style style, std::function<void()> click_handler)
    : x_(start_x),
      y_(start_y),
      label_(std::move(text)),
      style_(style),
      on_click_(std::move(click_handler)) {
    rebuild_points();
}

void button::set_position(float new_x, float new_y) {
    x_ = new_x;
    y_ = new_y;
    rebuild_points();
}

void button::set_label(const std::string& new_label) {
    label_ = new_label;
    rebuild_points();
}

void button::set_style(const button_style& new_style) {
    style_ = new_style;
    rebuild_points();
}

bool verify_overlap(Vector2 point, const Vector2* points) {
    const bool tri1 = CheckCollisionPointTriangle(point, points[0], points[1], points[2]);
    const bool tri2 = CheckCollisionPointTriangle(point, points[1], points[2], points[3]);
    return tri1 || tri2;
}

void button::update_and_draw(Vector2 mouse_pos, bool left_pressed) {
    rebuild_points();
    hovered_ = verify_overlap(mouse_pos, points_);
    if (hovered_ && left_pressed && on_click_) {
        on_click_();
    }

    const Color fill = hovered_ ? style_.hover_color : style_.bg_color;
    DrawTriangle(points_[0], points_[1], points_[2], fill);
    DrawTriangle(points_[1], points_[3], points_[2], fill);
    const float scale = get_ui_scale();
    const int font_size = std::max(1, static_cast<int>(std::round(30.0f * scale)));
    const int text_width = MeasureText(label_.c_str(), font_size);
    const float base_width = points_[3].x - points_[0].x;
    DrawText(label_.c_str(), static_cast<int>(points_[0].x + (base_width - text_width) / 2.0f),
             static_cast<int>(points_[0].y + (50.0f * scale - font_size) / 2.0f),
             font_size, style_.text_color);
}

button& container::add_button(float x, float y, std::string label, button_style style,
                             std::function<void()> on_click) {
    buttons_.push_back(std::make_unique<button>(
        button_key{}, x, y, std::move(label), style, std::move(on_click)));
    return *buttons_.back();
}

void container::update_and_draw(Vector2 mouse_pos, bool left_pressed) {
    if (!active_) return;

    for (auto& b : buttons_) {
        b->update_and_draw(mouse_pos, left_pressed);
        if (!active_) break;
    }
}

} // namespace megastgui