#ifndef GRAPHICS_RENDER_H
#define GRAPHICS_RENDER_H

#include "OpenGl/TextRender.h"
#include <string>

struct GLFWwindow;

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

    void drawRect(double x, double y, double w, double h, const Color& color) const;
    void drawRectOutline(double x, double y, double w, double h, const Color& color, float lineWidth = 1.0f) const;
    void drawLine(double x1, double y1, double x2, double y2, const Color& color, float lineWidth = 1.0f) const;

    void drawCircle(double cx, double cy, double radius, const Color& color, int segments = 32) const;
    void drawCircleOutline(double cx, double cy, double radius, const Color& color, float lineWidth = 1.0f, int segments = 32) const;

    double getTime() const;

    // 3. Disegno testo
    void drawText(const std::string& text, double x, double y, const Color& color, double scale = 2.0) const;
    double measureTextHeight(double scale = 2.0) const;


    void setRegionOrtho(int pxX, int pxY, int pxW, int pxH, int logicalW, int logicalH) const;
private:

    GLFWwindow* window_ = nullptr;
    TextRender font_;
    int sidebarWidth_;
};

#endif
