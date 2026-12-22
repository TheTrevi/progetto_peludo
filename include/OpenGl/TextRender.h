#ifndef GRAPHICS_TEXT_RENDER_H
#define GRAPHICS_TEXT_RENDER_H

#include <string>

class TextRender {
public:
    static const int glyphWidth = 5;
    static const int glyphHeight = 7;
    static const int glyphSpacing = 1;

    TextRender() = default;

    // origine in alto a sinistra a (x, y).
    void draw(const std::string& text, double x, double y, double scale = 2.0) const;

    double measureWidth(const std::string& text, double scale = 2.0) const;
    double measureHeight(double scale = 2.0) const;
};

#endif
