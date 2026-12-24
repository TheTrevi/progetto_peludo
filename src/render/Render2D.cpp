#include "render/Render2D.h"
#include "math/Vec2.h"
#include "math/Rect.h"
#include "render/Color.h"
#include <GLFW/glfw3.h>
#include <cmath>

void Render2D::setRegionOrtho(int framebufferX, int framebufferY, int framebufferWidth, int framebufferHeight,
                              int logicalWidth, int logicalHeight) const {
    // Delimita il rettangolo di disegno
    glViewport(framebufferX, framebufferY, framebufferWidth, framebufferHeight);

    // Matrice Projection, Identità
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // origine in alto a sinistra
    glOrtho(0.0, logicalWidth, logicalHeight, 0.0, -1.0, 1.0);

    // Matrici Model e View, Identità
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Render2D::drawRect(Vec2 start, double w, double h, const Color& color) const {
    glColor4f(color.r, color.g, color.b, color.a);
    glRectd(start.x, start.y, start.x + w, start.y + h);
}

void Render2D::drawRect(Rect rect, const Color& color) const {
    glColor4f(color.r, color.g, color.b, color.a);
    glRectd(rect.x, rect.y, rect.x + rect.w, rect.y + rect.h);
}

void Render2D::drawRectOutline(Vec2 start, double w, double h, const Color& color, float lineWidth) const {
    glColor4f(color.r, color.g, color.b, color.a);
    glLineWidth(lineWidth);
    glBegin(GL_LINE_LOOP);
    glVertex2d(start.x, start.y);
    glVertex2d(start.x + w, start.y);
    glVertex2d(start.x + w, start.y + h);
    glVertex2d(start.x, start.y + h);
    glEnd();
    glLineWidth(1.0f);
}

void Render2D::drawRectOutline(Rect rect, const Color& color, float lineWidth) const {
    glColor4f(color.r, color.g, color.b, color.a);
    glLineWidth(lineWidth);
    glBegin(GL_LINE_LOOP);
    glVertex2d(rect.x, rect.y);
    glVertex2d(rect.x + rect.w, rect.y);
    glVertex2d(rect.x + rect.w, rect.y + rect.h);
    glVertex2d(rect.x, rect.y + rect.h);
    glEnd();
    glLineWidth(1.0f);
}

void Render2D::drawLine(Vec2 start, Vec2 end, const Color& color, float lineWidth) const {
    glColor4f(color.r, color.g, color.b, color.a);
    glLineWidth(lineWidth);
    glBegin(GL_LINES);
    glVertex2d(start.x, start.y);
    glVertex2d(end.x, end.y);
    glEnd();
    glLineWidth(1.0f);
}

void Render2D::drawCircle(Vec2 start, double radius, const Color& color, int segments) const {
    if (radius <= 0.0 || segments < 3) {
        return;
    }

    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2d(start.x, start.y);
    for (int i = 0; i <= segments; ++i) {
        const double angle = 2 * 3.14159 * i / segments;
        glVertex2d(start.x + std::cos(angle) * radius, start.y + std::sin(angle) * radius);
    }
    glEnd();
}

void Render2D::drawCircleOutline(Vec2 start, double radius, const Color& color, float lineWidth, int segments) const {
    if (radius <= 0.0 || segments < 3) {
        return;
    }

    glColor4f(color.r, color.g, color.b, color.a);
    glLineWidth(lineWidth);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        const double angle = 2 * 3.14159 * i / segments;
        glVertex2d(start.x + std::cos(angle) * radius, start.y + std::sin(angle) * radius);
    }
    glEnd();
    glLineWidth(1.0f);
}

void Render2D::drawText(const std::string& text, Vec2 start, const Color& color, double scale) const {
    glColor4f(color.r, color.g, color.b, color.a);
    font_.draw(text, start.x, start.y, scale);
}

double Render2D::measureTextHeight(double scale) const {
    return font_.measureHeight(scale);
}
