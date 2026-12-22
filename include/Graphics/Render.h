#ifndef GRAPHICS_RENDER_H
#define GRAPHICS_RENDER_H

#include <string>
#include "TextRender.h"

struct GLFWwindow;

class Render {
public:
    static const int defaultSidebarWidth = 300;

    Render(int sidebarWidth = defaultSidebarWidth);
    ~Render();

    // Disabilità copia
    Render(const Render&) = delete;
    Render& operator=(const Render&) = delete;

    // 1. Gestione finestra
    bool openWindow(int width, int height, const char* title);
    void closeWindow();
    bool shouldClose() const;

    // Inizio-Fine riempimento buffer
    void beginFrame() const;
    void endFrame() const;

    GLFWwindow* windowHandle() const { return window_; }

    // 2. Divisione layout: sidebar a sinistra e contenuto a destra
    void beginSidebar(int& width, int& height) const;
    void beginContent(int& width, int& height) const;
    int sidebarWidth() const { return sidebarWidth_; }

    // 3. Disegno testo
    void drawText(const std::string& text,
                  double x, double y,
                  double scale = 2.0,
                  float r = 0.1f, float g = 0.1f, float b = 0.1f) const;

    // 4. Disegno input box
    void drawInputBox(const std::string& label,
                      const std::string& text,
                      double x, double y,
                      double w, double h,
                      bool focused = false) const;

private:
    void setRegionOrtho(int pxX, int pxY, int pxW, int pxH, int logicalW, int logicalH) const;

    GLFWwindow* window_ = nullptr;
    TextRender font_;
    int sidebarWidth_;
};

#endif // GRAPHICS_RENDER_H
