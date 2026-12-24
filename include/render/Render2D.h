#include "render/TextRender.h"
#include <string>

class Vec2;
struct Rect;
struct Color;

class Render2D {
public:
    // viewport in pixel + proiezione ortografica (coordinate logiche)
    void setRegionOrtho(int framebufferX, int framebufferY, int framebufferWidth, int framebufferHeight, int logicalWidth, int logicalHeight) const;

    void drawRect(Vec2 start, double w, double h, const Color& color) const;
    void drawRect(Rect rect, const Color& color) const;

    void drawRectOutline(Vec2 start, double w, double h, const Color& color, float lineWidth = 1.0f) const;
    void drawRectOutline(Rect rect, const Color& color, float lineWidth = 1.0f) const;

    void drawLine(Vec2 start, Vec2 end, const Color& color, float lineWidth = 1.0f) const;

    void drawCircle(Vec2 start, double radius, const Color& color, int segments = 32) const;
    void drawCircleOutline(Vec2 start, double radius, const Color& color, float lineWidth = 1.0f, int segments = 32) const;

    void drawText(const std::string& text, Vec2 start, const Color& color, double scale = 2.0) const;
    double measureTextHeight(double scale = 2.0) const;

private:
    TextRender font_;
};
