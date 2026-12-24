#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

#include "Button.h"
#include "InputBox.h"
#include "OpenGl/Events.h"

class Render;
class OrbitCamera;

class Menu {
public:
  enum class Field : std::size_t {
    Expression = 0, X0, Y0, Step, Threshold, MaxIter, XMin, XMax, YMin, YMax, Count
  };

  Menu(int sidebarWidth = 300);

  void bindEvents();
  void drawSidebar(Render &render) const;
  void drawRightScene(Render& render, const OrbitCamera &camera) const;

  // Accesso ai parametri
  std::string getText(Field field) const;
  double getDouble(Field field) const;
  int getInt(Field field) const;

  const std::string &getStatus() const { return status_; }

  int sidebarWidth() const { return sidebarWidth_; }

private:
  void createDefaultElements();
  void updateFocus(int newIndex);

  // Gestori eventi chiamati da EventManager
  bool onMousePressed(const Event &e);
  bool onCharInput(const Event &e);
  bool onKeyPressed(const Event &e);

  int sidebarWidth_;
  int focusedIndex_ = -1;
  std::string status_ = "Pronto";

  std::vector<InputBox> inputBoxes_;
  std::vector<Button> buttons_;
};

#endif
