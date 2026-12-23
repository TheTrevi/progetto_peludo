#include "Application.h"
#include <GLFW/glfw3.h>
#include <iostream>

Application::Application(int width, int height, const char* title)
    : width_(width), height_(height), title_(title) {}

bool Application::init() {
    if (!render_.openWindow(width_, height_, title_)) {
        std::cerr << "Errore: impossibile aprire la finestra.\n";
        return false;
    }

    EventManager::attach(render_.windowHandle());
    menu_ = Menu();
    setupEvents();
    return true;
}

void Application::setupEvents() {
    menu_.bindEvents();
}

void Application::run() {
    while (!render_.shouldClose()) {
        render_.beginFrame();

        menu_.drawSidebar(render_);

        render_.endFrame();
    }
}
