#include "Application.h"
#include "UIElements/Menu.h"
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
    camera_ = OrbitCamera();
    setupEvents();
    return true;
}

void Application::setupEvents() {

    EventManager::subscribe(EventType::MousePressed, [this](const Event& ev) {
        if (ev.mouseButton.button == GLFW_MOUSE_BUTTON_LEFT) {
            if (ev.mouseButton.x > menu_.sidebarWidth()) {
                camera_.onMouseDown(ev.mouseButton.x, ev.mouseButton.y);
            }
        }
        return false;
    });

    EventManager::subscribe(EventType::MouseReleased, [this](const Event& ev) {
        if (ev.mouseButton.button == GLFW_MOUSE_BUTTON_LEFT) {
            camera_.onMouseUp();
        }
        return false;
    });

    EventManager::subscribe(EventType::MouseMove, [this](const Event& ev) {
        camera_.onMouseMove(ev.vec2.x, ev.vec2.y);
        return false;
    });

    EventManager::subscribe(EventType::MouseScroll, [this](const Event& ev) {
        camera_.onScroll(ev.vec2.y);
        return false;
    });

    menu_.bindEvents();
}

void Application::run() {
    while (!render_.shouldClose()) {
        render_.beginFrame();

        menu_.drawSidebar(render_);
        menu_.drawRightScene(render_, camera_);

        render_.endFrame();
    }
}
