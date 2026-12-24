#include "UIElements/Menu.h"
#include "OpenGl/OrbitCamera.h"
#include "OpenGl/Render.h"

class Application {
public:
    Application(int width = 1000, int height = 650, const char* title = "Gradient Descent");

    bool init();
    void run();

private:
    void setupEvents();

    int width_;
    int height_;
    const char* title_;

    Render render_;
    Menu menu_;
    OrbitCamera camera_;
};
