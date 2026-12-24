#include "app/Application.h"
#include "app/Layout.h"
#include "ui/Sidebar.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include "system/Events.h"



bool Application::init(int width, int height, const char* title) {
    if (!window_.open(width, height, title)) {
        std::cerr << "Errore: impossibile aprire la finestra.\n";
        return false;
    }

    EventManager::attach(window_.handle());

    layout_ = Layout();
    camera_ = OrbitCamera();
    sidebar_.setBounds(layout_.sidebar(width, height));

    setupEvents();

    return true;
}

void Application::setupEvents() {

    EventManager::subscribe(EventType::MousePressed, [this](const Event& ev) {
        if (ev.mouseButton.button == GLFW_MOUSE_BUTTON_LEFT) {
            if (ev.mouseButton.x > layout_.getSidebarWidth()) {
                mousePressed = true;
                lastMouseX = ev.mouseButton.x;
                lastMouseY = ev.mouseButton.y;
            }
        }
        return false;
    });

    EventManager::subscribe(EventType::MouseReleased, [this](const Event& ev) {
        if (ev.mouseButton.button == GLFW_MOUSE_BUTTON_LEFT) {
            mousePressed = false;
        }
        return false;
    });

    EventManager::subscribe(EventType::MouseMove, [this](const Event& ev) {
        if (mousePressed) {
            camera_.orbit(ev.vec2.x - lastMouseX , ev.vec2.y - lastMouseY);
            lastMouseX = ev.vec2.x;
            lastMouseY = ev.vec2.y;
        }
        return false;
    });

    EventManager::subscribe(EventType::MouseScroll, [this](const Event& ev) {
        camera_.zoom(ev.vec2.y);
        return false;
    });

    sidebar_.bindEvents();
}

void Application::run() {
    while (!window_.shouldClose()) {

        int fbWidth, fbHeight;
        glfwGetFramebufferSize(window_.handle(), &fbWidth, &fbHeight);

        int winWidth, winHeight;
        glfwGetWindowSize(window_.handle(), &winWidth, &winHeight);

        double scale = static_cast<double>(fbWidth) / winWidth;

        sidebar_.setBounds(layout_.sidebar(winWidth, winHeight, scale));

        // DRAW CICLE
        window_.beginFrame();

        render2d_.setRegionOrtho(0, 0, fbWidth, fbHeight, winWidth, winHeight);
        sidebar_.draw(render2d_, glfwGetTime());
        render3d_.draw(camera_, layout_.content(winWidth, winHeight, scale));

        window_.endFrame();
    }
}
