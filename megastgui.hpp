#ifndef MEGASTGUI_HPP
#define MEGASTGUI_HPP

#include "raylib.h"
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace megastgui {

class container;

// UI coordinates are based on an 800x450 window.
float get_ui_scale();

enum class button_shapes {
    trapezoid,
    rectangle
};

struct button_style {
    Color text_color = RAYWHITE;
    Color bg_color = DARKGRAY;
    Color hover_color = {25, 85, 35, 255};
    button_shapes shape = button_shapes::trapezoid;
};

// Only container (and children) can make buttons.
class button_key {
    friend class container;
    button_key() = default;
};

class button {
public:
    button(button_key, float start_x, float start_y, std::string text,
           button_style style, std::function<void()> click_handler = nullptr);

    void set_position(float new_x, float new_y);
    void set_label(const std::string& new_label);
    void set_style(const button_style& new_style);

    const Vector2* get_points() const { return points_; }
    const std::string& get_label() const { return label_; }
    float get_x() const { return x_; }
    float get_y() const { return y_; }
    bool is_hovered() const { return hovered_; }

    void update_and_draw(Vector2 mouse_pos, bool left_pressed);

private:
    float x_ = 0.0f;
    float y_ = 0.0f;
    std::string label_;
    button_style style_;
    Vector2 points_[4]{};
    std::function<void()> on_click_;
    bool hovered_ = false;

    void rebuild_points();
};

class container {
public:
    virtual ~container() = default;

    void set_active(bool active) { active_ = active; }
    bool is_active() const { return active_; }

    // Buttons must be added via this, needing parent with class container.
    button& add_button(float x, float y, std::string label, button_style style = {},
                       std::function<void()> on_click = nullptr);

    virtual void update_and_draw(Vector2 mouse_pos, bool left_pressed);

protected:
    std::vector<std::unique_ptr<button>>& buttons() { return buttons_; }

private:
    bool active_ = false;
    std::vector<std::unique_ptr<button>> buttons_;
};


class menu : public container {};
class hud : public container {};
class message_box : public container {};

bool verify_overlap(Vector2 point, const Vector2* points);

} // namespace megastgui

#endif