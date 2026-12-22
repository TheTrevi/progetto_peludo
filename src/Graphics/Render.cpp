#include "Graphics/Render.h"

#include <GL/gl.h>
#include <GLFW/glfw3.h>

const double boxPaddingX = 6.0;
const double boxTextScale = 2.0;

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

    // Coordinate 2D logiche con origine (0, 0) in alto a sinistra
    const double left = 0.0;
    const double right = static_cast<double>(logicalWidth);
    const double bottom = static_cast<double>(logicalHeight);
    const double top = 0.0;
    const double nearPlane = -1.0;
    const double farPlane = 1.0;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(left, right, bottom, top, nearPlane, farPlane);

    // Ripristina una matrice MODELVIEW pulita per le chiamate di disegno successive
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Render::beginSidebar(int &width, int &height) const {
  width = 0;
  height = 0;
  if (!window_) {
    return;
  }

  int winW = 0, winH = 0, fbW = 0, fbH = 0;

  glfwGetWindowSize(window_, &winW, &winH);
  glfwGetFramebufferSize(window_, &fbW, &fbH);

  const double scaleX = static_cast<double>(fbW) / winW;
  const int sidebarPx = std::min(fbW, static_cast<int>(sidebarWidth_ * scaleX + 0.5));

  width = sidebarWidth_;
  height = winH;
  setRegionOrtho(0, 0, sidebarPx, fbH, width, height);

  // Sfondo barra laterale sinistra
  glColor3f(0.95f, 0.95f, 0.95f);
  glRectd(0.0, 0.0, width, height);

  // Linea verticale di separazione dal contenuto
  glColor3f(0.80f, 0.80f, 0.80f);
  glLineWidth(5.0f);
  glBegin(GL_LINES);
  glVertex2d(width, 0.0);
  glVertex2d(width, height);
  glEnd();
}

void Render::beginContent(int &width, int &height) const {
  width = 0;
  height = 0;
  if (!window_) {
    return;
  }

  int winW = 0, winH = 0, fbW = 0, fbH = 0;
  glfwGetWindowSize(window_, &winW, &winH);
  glfwGetFramebufferSize(window_, &fbW, &fbH);

  const double scaleX = static_cast<double>(fbW) / winW;
  const int sidebarPx =
      std::min(fbW, static_cast<int>(sidebarWidth_ * scaleX + 0.5));
  const int contentPx = fbW - sidebarPx;

  width = winW - sidebarWidth_;
  height = winH;
  if (width <= 0 || contentPx <= 0) {
    return;
  }

  setRegionOrtho(sidebarPx, 0, contentPx, fbH, width, height);

  glColor3f(1.0f, 1.0f, 1.0f);
  glRectd(0.0, 0.0, width, height);
}

void Render::drawText(const std::string &text, double x, double y, double scale,
                      float r, float g, float b) const {
  glColor3f(r, g, b);
  font_.draw(text, x, y, scale);
}

void Render::drawInpdrawInputBoxutBox(const std::string &label, const std::string &text,
                          double x, double y, double w, double h,
                          bool focused) const {

  const double textH = font_.measureHeight(boxTextScale);

  // Etichetta sopra la casella
  if (!label.empty()) {
    const float paddingBottom = 4.0f;
    drawText(label, x, y - textH - paddingBottom, boxTextScale, 0.30f, 0.30f,
             0.35f);
  }

  // Sfondo casella
  glColor3f(1.0f, 1.0f, 1.0f);
  glRectd(x, y, x + w, y + h);

  // Bordo (blu se selezionata)
  if (focused) {
    glColor3f(0.15f, 0.40f, 0.85f);
  } else {
    glColor3f(0.75f, 0.75f, 0.78f);
  }

  glLineWidth(focused ? 2.0f : 1.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2d(x, y);
  glVertex2d(x + w, y);
  glVertex2d(x + w, y + h);
  glVertex2d(x, y + h);
  glEnd();
  glLineWidth(1.0f);

  // Taglio del testo se eccede la larghezza della casella
  const double maxLenght =
      (TextRender::glyphWidth + TextRender::glyphSpacing) * boxTextScale;

  const float cursorWidth = 2.0f;
  const double usableWidth = w - cursorWidth * boxPaddingX;

  size_t maxChars = 0;
  if (usableWidth > 0.0) {
    maxChars = static_cast<size_t>(usableWidth / maxLenght);
  }

  std::string shown = text;
  if (focused)
    shown += "_";

  if (maxChars == 0) {
    shown.clear();
  } else if (shown.size() > maxChars) {
    shown = shown.substr(shown.size() - maxChars);
  }

  const double textY = y + (h - textH) * 0.5;
  drawText(shown, x + boxPaddingX, textY, boxTextScale, 0.10f, 0.10f, 0.10f);
}
