#include "ui/Button.h"
#include "math/Vec2.h"
#include "render/Render2D.h"
#include "render/Color.h"

Button::Button(std::string label, const Rect& bounds, std::function<void()> onClick)
    : label_(std::move(label)), bounds_(bounds), onClick_(std::move(onClick)) {}

bool Button::handleClick(double px, double py) const {
    if (!bounds_.contains(px, py)) {
        return false;
    }
    if (onClick_) {
        onClick_();
    }
    return true;
}

void Button::draw(const Render2D& render) const {
    render.drawRect(bounds_, Color(0.20f, 0.50f, 0.80f));

    const double textY = bounds_.y + (bounds_.h - render.measureTextHeight()) * 0.5;
    render.drawText(label_, Vec2{bounds_.x + 12.0, textY}, Color(1.0f, 1.0f, 1.0f));
}
