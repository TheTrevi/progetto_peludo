#ifndef SIDEBAR_H
#define SIDEBAR_H

#include "math/Rect.h"
#include "ui/InputBox.h"
#include "ui/Button.h"

#include <string>
#include <vector>



class Event;
class Render2D;

class Sidebar {
public:
    enum class Field : std::size_t {
        Expression = 0, X0, Y0, Step, Threshold, MaxIter, Resolution, XMin, XMax, YMin, YMax, Count
    };

    Sidebar(Rect bounds): bounds_(bounds) {
        createInputBoxes();
    }
    Sidebar(): bounds_({0.0,0.0,0.0,0.0}) {
        createInputBoxes();
    }

    // NO COPIE
    Sidebar(const Sidebar&) = delete;
    Sidebar& operator=(const Sidebar&) = delete;

    void bindEvents();
    void setBounds(const Rect& bounds) { bounds_ = bounds; }
    void addButton(Button btn);

    void draw(const Render2D& render, double time) const;

    // false se il testo non è un numero valido (non dovrebbe succedere)
    const std::string& getText(Field field) const;
    bool getDouble(Field field, double& value) const;
    bool getInt(Field field, int& value) const;

    void setStatus(const std::string& status) { status_ = status; }

private:
    void createInputBoxes();
    void updateFocus(int newIndex);

    bool onMousePressed(const Event& e);
    bool onCharInput(const Event& e);
    bool onKeyPressed(const Event& e);

    Rect bounds_;
    int focusedIndex_ = -1;
    std::string status_ = "Ready";
    std::vector<InputBox> inputBoxes_;
    std::vector<Button> buttons_;
};

#endif
