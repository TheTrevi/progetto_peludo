#include "app/Application.h"
#include "app/Layout.h"
#include "graph/SurfaceSampler.h"
#include "ui/Button.h"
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

    Button btn = Button("Apply Config", {70.0 , 150.0 + 5 * 55.0, 170.0, 40.0}, [this](){updateValues();});
    sidebar_.addButton(btn);

    fun_.newParse("1/x");

    setupEvents();
    updateValues();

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

    EventManager::subscribe(EventType::MouseScroll, [this](const Event& ev) {
        camera_.zoom(ev.vec2.y);
        return false;
    });


    EventManager::subscribe(EventType::KeyPressed, [this](const Event& ev) {
        if (ev.key.key == GLFW_KEY_ENTER) {
            updateValues();
            return true;
        }
        return false;
    });

    sidebar_.bindEvents();
}

void Application::updateValues() {
    // Expression = 0, X0, Y0, Step, Threshold, MaxIter, XMin, XMax, YMin, YMax, Count
    Function temp;
    const bool ok = temp.newParse(sidebar_.getText(Sidebar::Field::Expression));
    if (!ok) {
        sidebar_.setStatus(temp.getErrorMessage());
        return;
    } else {
        fun_.newParse(sidebar_.getText(Sidebar::Field::Expression));
        sidebar_.setStatus("Pronto");
    }

    double xMinDom;
    double xMaxDom;
    double yMinDom;
    double yMaxDom;
    int resolution;

    sidebar_.getDouble(Sidebar::Field::XMin, xMinDom);
    sidebar_.getDouble(Sidebar::Field::XMax, xMaxDom);
    sidebar_.getDouble(Sidebar::Field::YMin, yMinDom);
    sidebar_.getDouble(Sidebar::Field::YMax, yMaxDom);
    sidebar_.getInt(Sidebar::Field::Resolution, resolution);

    std::cout << "Expression: " << sidebar_.getText(Sidebar::Field::Expression) << ", " << ok << '\n'
                  << "XMin: " << xMinDom << '\n'
                  << "XMax: " << xMaxDom << '\n'
                  << "YMin: " << yMinDom << '\n'
                  << "YMax: " << yMaxDom << '\n'
                  << "Resolution: " << resolution << std::endl;

    surf_.updateValues(
        fun_,
        xMinDom,
        xMaxDom,
        yMinDom,
        yMaxDom,
        resolution
    );
    Mesh mesh = surf_.sample();
    render3d_.setMesh(mesh);
    prog_ = 0;
    return;
}

void Application::run() {


    while (!window_.shouldClose()) {

        int fbWidth, fbHeight;
        glfwGetFramebufferSize(window_.handle(), &fbWidth, &fbHeight);

        int winWidth, winHeight;
        glfwGetWindowSize(window_.handle(), &winWidth, &winHeight);

        double scale = static_cast<double>(fbWidth) / winWidth;

        sidebar_.setBounds(layout_.sidebar(winWidth, winHeight, scale));
        if (prog_ < 1.0) prog_ += 0.01;
        if (prog_ > 1.0) prog_ = 1.0;

        // DRAW CICLE
        window_.beginFrame();

        render2d_.setRegionOrtho(0, 0, fbWidth, fbHeight, winWidth, winHeight);
        sidebar_.draw(render2d_, glfwGetTime());
        render3d_.draw(camera_, layout_.content(winWidth, winHeight, scale), prog_);

        window_.endFrame();
    }
}
