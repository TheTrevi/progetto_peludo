#include "render/OrbitCamera.h"
#include "render/Render3D.h"
#include "render/Render2D.h"
#include "system/Window.h"
#include "app/Layout.h"
#include "ui/Sidebar.h"

class Application {
public:
    Application() = default;

    bool init(int width = 1000, int height = 650, const char* title = "Gradient Descent");
    void run();

private:
    void setupEvents();

    bool mousePressed = false;
    double lastMouseX = 0;
    double lastMouseY = 0;


    Window window_;
    Sidebar sidebar_;
    OrbitCamera camera_;

    Layout layout_;
    Render2D render2d_;
    Render3D render3d_;

};
