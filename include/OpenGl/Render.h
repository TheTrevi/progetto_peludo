#ifndef GRAPHICS_RENDER_H
#define GRAPHICS_RENDER_H

#include "OpenGl/TextRender.h"
#include <string>

struct GLFWwindow;
class Vec2;
class Vec3;

struct Color {
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    float a = 1.0f;

    Color(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
};

class Render {
public:
    static const int defaultSidebarWidth = 300;

    Render(int sidebarWidth = defaultSidebarWidth);
    ~Render();

    // Disabilità copia
    Render(const Render&) = delete;
    Render& operator=(const Render&) = delete;

    // Gestione finestra
    bool openWindow(int width, int height, const char* title);
    void closeWindow();
    bool shouldClose() const;

    // Inizio-Fine riempimento buffer
    void beginFrame() const;
    void endFrame() const;

    GLFWwindow* windowHandle() const { return window_; }

    int sidebarWidth() const { return sidebarWidth_; }

    void drawRect(Vec2 start, double w, double h, const Color& color) const;
    void drawRectOutline(Vec2 start, double w, double h, const Color& color, float lineWidth = 1.0f) const;
    void drawLine(Vec2 start, Vec2 end, const Color& color, float lineWidth = 1.0f) const;

    void drawCircle(Vec2 start, double radius, const Color& color, int segments = 32) const;
    void drawCircleOutline(Vec2 start, double radius, const Color& color, float lineWidth = 1.0f, int segments = 32) const;

    double getTime() const;

    // 3. Disegno testo
    void drawText(const std::string& text, Vec2 start, const Color& color, double scale = 2.0) const;
    double measureTextHeight(double scale = 2.0) const;


    void setRegionOrtho(int framebufferX, int framebufferY, int framebufferWidth, int framebufferHeight, int logicalWidth, int logicalHeight) const;

private:

    GLFWwindow* window_ = nullptr;
    TextRender font_;
    int sidebarWidth_;
};

#endif
