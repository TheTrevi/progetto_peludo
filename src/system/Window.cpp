#include "system/Window.h"

#include <GLFW/glfw3.h>

Window::~Window() { close(); }

bool Window::open(int width, int height, const char* title) {
    if (handle_ || !glfwInit()) {
        return false;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);
    handle_ = glfwCreateWindow(width, height, title, nullptr, nullptr);

    if (!handle_) {
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(handle_);
    glfwSwapInterval(1);
    return true;
}

void Window::close() {
    if (!handle_) {
        return;
    }
    glfwDestroyWindow(handle_);
    handle_ = nullptr;
    glfwTerminate();
}

bool Window::shouldClose() const {
    return !handle_ || glfwWindowShouldClose(handle_);
}

void Window::beginFrame() const {
    if (!handle_) {
        return;
    }

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
}

void Window::endFrame() const {
    if (!handle_) {
        return;
    }
    glfwSwapBuffers(handle_);
    glfwWaitEventsTimeout(0.1);
}

Size Window::size() const {
    Size s;
    if (handle_) {
        glfwGetWindowSize(handle_, &s.width, &s.height);
    }
    return s;
}

Size Window::framebufferSize() const {
    Size s;
    if (handle_) {
        glfwGetFramebufferSize(handle_, &s.width, &s.height);
    }
    return s;
}

double Window::getTime() const {
    return glfwGetTime();
}
