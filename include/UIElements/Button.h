#include <functional>
#include <string>
#include "OpenGl/Render.h"

class Button {
public:
    Button(std::string label, double x, double y, double w, double h, std::function<void()> onClick);

    bool contains(double x, double y) const;
    bool handleClick(double x, double y) const;
    void draw(Render& render) const;
    void changeRect(double x, double y, double w, double h);

private:
    std::string label;
    double x, y, w, h;
    std::function<void()> onClick;
};
