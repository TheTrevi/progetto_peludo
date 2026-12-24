#ifndef UI_BUTTON_H
#define UI_BUTTON_H

#include "math/Rect.h"
#include <functional>
#include <string>

class Render2D;

class Button {
public:
    Button(std::string label, const Rect& bounds, std::function<void()> onClick);

    bool contains(double px, double py) const { return bounds_.contains(px, py); }
    bool handleClick(double px, double py) const;
    void draw(const Render2D& render) const;
    void setBounds(const Rect& bounds) { bounds_ = bounds; }

private:
    std::string label_;
    Rect bounds_;
    std::function<void()> onClick_;
};

#endif
