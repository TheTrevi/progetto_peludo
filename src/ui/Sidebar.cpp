#include "ui/Sidebar.h"
#include "math/Vec2.h"
#include "render/Render2D.h"
#include "render/Color.h"
#include "system/Events.h"
#include "ui/Button.h"

#include <GLFW/glfw3.h>
#include <string>

void Sidebar::createInputBoxes() {
    struct FieldConfig {
        const char* label;
        const char* value;
        InputBoxTypes type;
    };

    // stesso ordine di Field, dopo Expression
    const FieldConfig configs[] = {
        {"x0",       "1.7",   InputBoxTypes::Double},
        {"y0",       "-1.45", InputBoxTypes::Double},
        {"passo",    "0.18",  InputBoxTypes::Double},
        {"soglia",   "0.01",  InputBoxTypes::Double},
        {"max iter", "50",    InputBoxTypes::Integer},
        {"resolution", "100", InputBoxTypes::Integer},
        {"x min",    "-5",    InputBoxTypes::Double},
        {"x max",    "5",     InputBoxTypes::Double},
        {"y min",    "-5",    InputBoxTypes::Double},
        {"y max",    "5",     InputBoxTypes::Double}
    };

    InputBox inp = InputBox("f(x,y)", "sin(x+y)", InputBoxTypes::String, Rect(20.0, 82.0, 260.0, 26.0));
    inputBoxes_.push_back(inp);

    // griglia a 2 colonne, con "max iter" da solo sulla sua riga
    for (int i = 0; i < 10; ++i) {
        const Rect box(20.0 + (i% 2) * 135.0, 150.0 + (i / 2) * 55.0, 125.0, 26.0);
        InputBox inp = InputBox(configs[i].label, configs[i].value, configs[i].type, box);
        inputBoxes_.push_back(inp);
    }
}

void Sidebar::addButton(Button btn) {
    buttons_.push_back(btn);
}

void Sidebar::bindEvents() {
    EventManager::subscribe(EventType::MousePressed, [this](const Event& e) { return onMousePressed(e); });
    EventManager::subscribe(EventType::CharInput, [this](const Event& e) { return onCharInput(e); });
    EventManager::subscribe(EventType::KeyPressed, [this](const Event& e) { return onKeyPressed(e); });
    EventManager::subscribe(EventType::KeyRepeated, [this](const Event& e) { return onKeyPressed(e); });
}

void Sidebar::updateFocus(int newIndex) {
    if (focusedIndex_ >= 0) {
        inputBoxes_[focusedIndex_].setFocused(false);
    }
    focusedIndex_ = newIndex;
    if (focusedIndex_ >= 0) {
        inputBoxes_[focusedIndex_].setFocused(true);
    }
}

bool Sidebar::onMousePressed(const Event& e) {
    if (e.mouseButton.button != GLFW_MOUSE_BUTTON_LEFT) {
        return false;
    }

    const double mx = e.mouseButton.x;
    const double my = e.mouseButton.y;

    // Click fouri dalla sidebar.
    if (!bounds_.contains(mx, my)) {
        updateFocus(-1);
        return false;
    }

    for (Button btn: buttons_) {
        if (btn.handleClick(mx, my)) return true;
    }

    int found = -1;
    for (std::size_t i = 0; i < inputBoxes_.size(); ++i) {
        if (inputBoxes_[i].contains(mx, my)) {
            found = static_cast<int>(i);
            break;
        }
    }
    updateFocus(found);

    if (found < 0) {
        for (const Button& button : buttons_) {
            if (button.handleClick(mx, my)) {
                break;
            }
        }
    }
    return true;
}

bool Sidebar::onCharInput(const Event& e) {
    if (focusedIndex_ < 0) {
        return false;
    }
    inputBoxes_[focusedIndex_].appendChar(e.charInput.codepoint);
    return true;
}

bool Sidebar::onKeyPressed(const Event& e) {
    const int key = e.key.key;

    if (key == GLFW_KEY_TAB) {
        updateFocus((focusedIndex_ + 1) % static_cast<int>(inputBoxes_.size()));
        return true;
    }

    if (focusedIndex_ < 0) {
        return false;
    }

    if (key == GLFW_KEY_ESCAPE) {
        updateFocus(-1);
        return true;
    }

    if (key == GLFW_KEY_BACKSPACE) {
        inputBoxes_[focusedIndex_].backspace();
        return true;
    }
    return false;
}

const std::string& Sidebar::getText(Field field) const {
    return inputBoxes_[static_cast<std::size_t>(field)].getText();
}

bool Sidebar::getDouble(Field field, double& value) const {
    try {
        value = std::stod(getText(field));
    } catch (...) {
        return false;
    }

    return true;
}

bool Sidebar::getInt(Field field, int& value) const {
    try {
        value = std::stoi(getText(field));
    } catch (...) {
        return false;
    }

    return true;
}

void Sidebar::draw(const Render2D& render, double time) const {
    render.drawRect(bounds_, Color(0.95f, 0.95f, 0.95f));
    render.drawRect(Rect(bounds_.x + bounds_.w - 2.0, bounds_.y, 2.0, bounds_.h), Color(0.80f, 0.80f, 0.80f));

    for (const InputBox& box : inputBoxes_) {
        box.draw(render, time);
    }
    for (const Button& button : buttons_) {
        button.draw(render);
    }

    render.drawText(status_, Vec2{bounds_.x + 20.0, bounds_.y + bounds_.h - 30.0}, Color(0.30f, 0.30f, 0.30f));
}
