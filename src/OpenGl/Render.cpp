#include "OpenGl/Render.h"

#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <cmath>


Render::Render(int sidebarWidth) : sidebarWidth_(sidebarWidth > 0 ? sidebarWidth : defaultSidebarWidth) {}

Render::~Render() { closeWindow(); }

bool Render::openWindow(int width, int height, const char *title) {
  if (window_ || !glfwInit()) {
    return false;
  }

  glfwWindowHint(GLFW_SAMPLES, 4);
  window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);

  if (!window_) {
    glfwTerminate();
    return false;
  }

  glfwMakeContextCurrent(window_);
  glfwSwapInterval(1);
  return true;
}

void Render::closeWindow() {
  if (!window_) {
    return;
  }
  glfwDestroyWindow(window_);
  window_ = nullptr;
  glfwTerminate();
}

bool Render::shouldClose() const {
  return !window_ || glfwWindowShouldClose(window_);
}

void Render::beginFrame() const {
  if (!window_) {
    return;
  }

  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glEnable(GL_BLEND);
  glEnable(GL_LINE_SMOOTH);
}

void Render::endFrame() const {
  if (!window_) {
    return;
  }
  glfwSwapBuffers(window_);
  glfwWaitEventsTimeout(0.1);
}

void Render::setRegionOrtho(int framebufferX, int framebufferY, int framebufferWidth, int framebufferHeight, int logicalWidth, int logicalHeight) const {

    // Delimita il rettangolo di disegno
    glViewport(framebufferX, framebufferY, framebufferWidth, framebufferHeight);

    const double left = 0.0;
    const double right = static_cast<double>(logicalWidth);
    const double bottom = static_cast<double>(logicalHeight);
    const double top = 0.0;
    const double nearPlane = -1.0;
    const double farPlane = 1.0;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(left, right, bottom, top, nearPlane, farPlane);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Render::drawRect(double x, double y, double w, double h, const Color& color) const {
    glColor4f(color.r, color.g, color.b, color.a);
    glRectd(x, y, x + w, y + h);
}

void Render::drawRectOutline(double x, double y, double w, double h, const Color& color, float lineWidth) const {
    glColor4f(color.r, color.g, color.b, color.a);
    glLineWidth(lineWidth);
    glBegin(GL_LINE_LOOP);
    glVertex2d(x, y);
    glVertex2d(x + w, y);
    glVertex2d(x + w, y + h);
    glVertex2d(x, y + h);
    glEnd();
    glLineWidth(1.0f);
}

void Render::drawLine(double x1, double y1, double x2, double y2, const Color& color, float lineWidth) const {
    glColor4f(color.r, color.g, color.b, color.a);
    glLineWidth(lineWidth);
    glBegin(GL_LINES);
    glVertex2d(x1, y1);
    glVertex2d(x2, y2);
    glEnd();
    glLineWidth(1.0f);
}

void Render::drawCircle(double cx, double cy, double radius, const Color& color, int segments) const {
    if (radius <= 0.0 || segments < 3) {
        return;
    }

    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2d(cx, cy);
    for (int i = 0; i <= segments; ++i) {
        const double angle = 2 * 3.14159f * i / segments;
        glVertex2d(cx + std::cos(angle) * radius, cy + std::sin(angle) * radius);
    }
    glEnd();
}

void Render::drawCircleOutline(double cx, double cy, double radius,const Color& color, float lineWidth, int segments) const {
    if (radius <= 0.0 || segments < 3) {
        return;
    }

    glColor4f(color.r, color.g, color.b, color.a);
    glLineWidth(lineWidth);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        const double angle = 2 * 3.14159f  * i / segments;
        glVertex2d(cx + std::cos(angle) * radius, cy + std::sin(angle) * radius);
    }
    glEnd();
    glLineWidth(1.0f);
}

void Render::drawText(const std::string& text, double x, double y, const Color& color, double scale) const {
    glColor4f(color.r, color.g, color.b, color.a);
    font_.draw(text, x, y, scale);
}

double Render::measureTextHeight(double scale) const {
    return font_.measureHeight(scale);
}

double Render::getTime() const {
    return glfwGetTime();
}
