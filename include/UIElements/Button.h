#include <functional>
#include <string>
#include "OpenGl/Render.h"

class Button {
public:
    Button(std::string label, double x, double y, double w, double h, std::function<void()> onClick);

    bool inside(double px, double py) const;
    bool handleClick(double px, double py) const;
    void draw(Render& render) const;
    void changeRect(double px, double py, double pw, double ph);

private:
    std::string label;
    double x, y, w, h;
    std::function<void()> onClick;
};
