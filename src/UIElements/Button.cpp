#include "UIElements/Button.h"
#include "OpenGl/Render.h"
#include "Vec2.h"

Button::Button(std::string label, double x, double y, double w, double h,std::function<void()> onClick) {
    this->label = label;
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
    this->onClick = onClick;
}

bool Button::inside(double px, double py) const {
    return px >= x && px<= x+w && py >= y && py <= y+h;
}

bool Button::handleClick(double px, double py) const {
    if (inside(px, py)) {
        onClick();
        return true;
    }
    return false;
}

void Button::draw(Render& render) const {
    render.drawRect({x,y}, w, h, {0.20f, 0.45f, 0.85f, 1.0f});

    const double textScale = 2.0;
    const double textX = x + 12.0;
    const double textY = y + (h * 0.5) - 7.0;

    render.drawText(label, {textX, textY}, Color{1.0f, 1.0f, 1.0f, 1.0f}, textScale);
}

void Button::changeRect(double px, double py, double pw, double ph) {
    x = px;
    y = py;
    w = pw;
    h = ph;
}
