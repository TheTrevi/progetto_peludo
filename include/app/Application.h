#include "graph/SurfaceSampler.h"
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
    void updateValues();

private:
    void setupEvents();

    bool mousePressed = false;
    double lastMouseX = 0;
    double lastMouseY = 0;
    float prog_ = 0;

    Function fun_;
    SurfaceSampler surf_;

    Window window_;
    Sidebar sidebar_;
    OrbitCamera camera_;

    Layout layout_;
    Render2D render2d_;
    Render3D render3d_;

};
