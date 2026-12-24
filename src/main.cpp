#include "app/Application.h"

int main() {
    Application app{};
    if (!app.init(1000, 650, "Gradient Descent")) {
        return 1;
    }
    app.run();
    return 0;
}
