#pragma once

#include "includegui.hpp"

struct GLFWwindow;

namespace gui {
    class Window {
    public:
        Window() = default;
        ~Window();

        Window(const Window&) = delete;
        Window &operator = (const Window&) = delete;
        Window(Window&&) = delete;
        Window &operator = (Window&&) = delete;

        bool init(int height, int width, std::string_view title);

        bool should_close() const;
        void poll_events();
        void begin_frame(float r = 0.08f, float g = 0.09f, float b = 0.12f);
        void end_frame();

        int width() const { return this->width_; };
        int height() const { return this->height_; };

        double mouse_x() const { return mouse_x_; };
        double mouse_y() const { return mouse_y_; };

        bool mouse_down() const { return mouse_down_; };
        bool mouse_clicked() const { return mouse_clicked_; };

    private:
        static void framebuffer_size_callback(GLFWwindow *win, int w, int h);

        GLFWwindow *handle_ = nullptr;
        bool glfw_initialized_ = false;

        int width_ = 0;
        int height_ = 0;

        double mouse_x_ = 0.0;
        double mouse_y_ = 0.0;

        bool mouse_down_ = false;
        bool mouse_clicked_ = false;
    };
}
