#ifndef RECT_H
#define RECT_H
#include "string"
#include <sstream>

struct Rect {
    double x = 0, y = 0, w = 0, h = 0;

    Rect(double x, double y, double w, double h) : x(x), y(y), w(w), h(h) {}

    bool contains(double px, double py) const {
        return px >= x && px < x + w && py >= y && py < y + h;
    }

    std::string toString() const {
        std::ostringstream ss;
        ss << "(" << x << ", " << y << " - " << w << ", " << h <<  ")";
        return ss.str();
    }

};

#endif
