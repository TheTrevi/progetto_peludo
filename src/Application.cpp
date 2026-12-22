#include "Application.h"

#include "Events.h"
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
    setupEvents();
    return true;
}

void Application::setupEvents() {
    return;
}

void Application::run() {
    while (!render_.shouldClose()) {
        render_.beginFrame();

        int sidebarW, sidebarH;
        render_.beginSidebar(sidebarW, sidebarH);

        int contentW, contentH;
        render_.beginContent(contentW, contentH);

        render_.endFrame();
    }
}
