#include "Application.h"

int main() {
    Application app(1000, 650, "Gradient Descent");
    if (!app.init()) {
        return 1;
    }
    app.run();
    return 0;
}
