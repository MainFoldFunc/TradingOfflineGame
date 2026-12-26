#include "window.hpp"

namespace gui {

namespace {

void glfw_error_callback(int code, const char* desc) {
    std::println(stderr, "GLFW error ({}): {}", code, desc);
}

} // namespace

Window::~Window() {
    if (handle_) {
        glfwDestroyWindow(handle_);
        handle_ = nullptr;
    }
    if (glfw_initialized_) {
        glfwTerminate();
        glfw_initialized_ = false;
    }
}

bool Window::init(int width, int height, std::string_view title) {
    glfwSetErrorCallback(glfw_error_callback);

    if (!glfwInit()) {
        std::println(stderr, "Failed to initialize GLFW");
        return false;
    }
    glfw_initialized_ = true;

    // Request OpenGL 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    const std::string title_str(title);
    handle_ = glfwCreateWindow(width, height, title_str.c_str(), nullptr, nullptr);
    if (!handle_) {
        std::println(stderr, "Failed to create GLFW window");
        return false;
    }

    glfwMakeContextCurrent(handle_);
    glfwSwapInterval(1); // VSync: locks frame rate to your monitor refresh rate

    // Load OpenGL 3.3 Core function pointers via GLAD
    if (!gladLoadGLLoader(std::bit_cast<GLADloadproc>(&glfwGetProcAddress))) {
        std::println(stderr, "Failed to initialize GLAD");
        return false;
    }

    // Store `this` so static GLFW callbacks can update this Window instance
    glfwSetWindowUserPointer(handle_, this);
    glfwSetFramebufferSizeCallback(handle_, framebuffer_size_callback);

    // Query actual sizes (important on Wayland tiling WMs and HiDPI displays)
    int fb_w = 0, fb_h = 0;
    glfwGetFramebufferSize(handle_, &fb_w, &fb_h);
    glfwGetWindowSize(handle_, &width_, &height_);
    glViewport(0, 0, fb_w, fb_h);

    return true;
}

bool Window::should_close() const {
    return !handle_ || glfwWindowShouldClose(handle_);
}

void Window::poll_events() {
    glfwPollEvents();

    if (glfwGetKey(handle_, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(handle_, GLFW_TRUE);
    }

    glfwGetWindowSize(handle_, &width_, &height_);
    glfwGetCursorPos(handle_, &mouse_x_, &mouse_y_);

    const bool down_now = glfwGetMouseButton(handle_, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    mouse_clicked_ = down_now && !mouse_down_;
    mouse_down_ = down_now;
}

void Window::begin_frame(float r, float g, float b) {
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Window::end_frame() {
    glfwSwapBuffers(handle_);
}

void Window::framebuffer_size_callback(GLFWwindow* win, int w, int h) {
    glViewport(0, 0, w, h);
    if (auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win))) {
        glfwGetWindowSize(win, &self->width_, &self->height_);
    }
}

} // namespace gui

