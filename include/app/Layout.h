#ifndef LAYOUT_H
#define LAYOUT_H

#include "math/Rect.h"
// Cordinate Logiche, si può passare scale.
// Divisione dello schermo.

struct Layout {
    static constexpr double defaultSidebarWidth = 300.0;
    double sidebarWidth = defaultSidebarWidth;

    double getSidebarWidth() {return sidebarWidth;}

    Rect sidebar(double windowWidth, double windowHeight, double scale = 1.0) const {
        if (windowWidth < sidebarWidth)
            return {0.0, 0.0, windowWidth * scale, windowHeight * scale};
        return {0.0, 0.0, sidebarWidth, windowHeight};
    }

    Rect content(double windowWidth, double windowHeight, double scale = 1.0) const {
        if (windowWidth - sidebarWidth < 0)
            return {sidebarWidth * scale, 0.0, 0.0, windowHeight * scale};

        return {sidebarWidth * scale, 0.0, (windowWidth - sidebarWidth) * scale, windowHeight * scale};
    }
};

#endif
