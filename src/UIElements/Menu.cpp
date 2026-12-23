#include <GLFW/glfw3.h>
#include <iostream>
#include "UIElements/Menu.h"
#include "OpenGl/Render.h"

Menu::Menu(int sidebarWidth)
    : sidebarWidth_(sidebarWidth > 0 ? sidebarWidth : 300) {
    createDefaultElements();
}

void Menu::createDefaultElements() {
    inputBoxes_.reserve(static_cast<size_t>(Field::Count));

    InputBox function{"f(x,y)", "x^2+y^2", InputBoxTypes::String, 20.0, 82.0, 260.0, 26.0};
    inputBoxes_.push_back(function);

    // Griglia a 2 colonne per 9 parametri
    struct FieldConfig {
        const char* label;
        const char* initialValue;
        InputBoxTypes type;
    };

    const FieldConfig configs[9] = {
        {"x0",       "1.7",   InputBoxTypes::Double},
        {"y0",       "-1.45", InputBoxTypes::Double},
        {"passo",    "0.18",  InputBoxTypes::Double},
        {"soglia",   "0.01",  InputBoxTypes::Double},
        {"max iter", "50",    InputBoxTypes::Integer},
        {"x min",    "-2",    InputBoxTypes::Double},
        {"x max",    "2",     InputBoxTypes::Double},
        {"y min",    "-2",    InputBoxTypes::Double},
        {"y max",    "2",     InputBoxTypes::Double}
    };


    constexpr int nColumn = 2;
    constexpr double xStart = 20.0, yStart = 150.0;
    constexpr double xPadding = 135.0, yPadding = 55.0;

    // Numero di colonne 2;
    for (int i = 0; i < 9; ++i) {
        // Il quinto lo voglio da solo
        const int cell = (i < 5) ? i : (i + 1);
        const double x = xStart + (cell % nColumn) * xPadding;
        const double y = yStart + (cell/ nColumn) * yPadding;

        inputBoxes_.push_back(InputBox(
            configs[i].label,
            configs[i].initialValue,
            configs[i].type,
            x, y,
            125.0, 26.0
        ));
    }
}

void Menu::bindEvents() {
    EventManager::subscribe(EventType::MousePressed, [this](const Event& e) {
        return onMousePressed(e);
    });
    EventManager::subscribe(EventType::CharInput, [this](const Event& e) {
        return onCharInput(e);
    });
    EventManager::subscribe(EventType::KeyPressed, [this](const Event& e) {
        return onKeyPressed(e);
    });
}

void Menu::updateFocus(int newIndex) {
    if (focusedIndex_ >= 0) {
        inputBoxes_[static_cast<std::size_t>(focusedIndex_)].setFocused(false);
    }
    focusedIndex_ = newIndex;
    if (focusedIndex_ >= 0) {
        inputBoxes_[static_cast<std::size_t>(focusedIndex_)].setFocused(true);
    }
}

bool Menu::onMousePressed(const Event& e) {
    if (e.mouseButton.button != GLFW_MOUSE_BUTTON_LEFT) {
        return false;
    }

    const double mx = e.mouseButton.x;
    const double my = e.mouseButton.y;

    // Click Fuori da sidebar, quindi si fa niente ma focus va via.
    if (mx > sidebarWidth_) {
        updateFocus(-1);
        return false;
    }

    int found = -1;
    for (std::size_t i = 0; i < inputBoxes_.size(); ++i) {
        if (inputBoxes_[i].inside(mx, my)) {
            found = static_cast<int>(i);
            break;
        }
    }

    updateFocus(found);
    return found >= 0;
}

bool Menu::onCharInput(const Event& e) {

    // Qui bisogna poi gestire se facciamo il GOLF
    // Anche se penso facciamo una classe apparte/non so
    if (focusedIndex_ < 0) {
        return false;
    }

    inputBoxes_[static_cast<std::size_t>(focusedIndex_)].appendChar(e.charInput.codepoint);
    return true;
}

bool Menu::onKeyPressed(const Event& e) {
    const int key = e.key.key;

    if (key == GLFW_KEY_TAB && !inputBoxes_.empty()) {
        const int next = (focusedIndex_ + 1) % static_cast<int>(inputBoxes_.size());
        updateFocus(next);
        return true;
    }

    if (key == GLFW_KEY_ESCAPE && focusedIndex_ >= 0) {
        updateFocus(-1);
        return true;
    }

    if (key == GLFW_KEY_BACKSPACE && focusedIndex_ >= 0) {
        inputBoxes_[static_cast<std::size_t>(focusedIndex_)].backspace();
        return true;
    }

    return false;
}

void Menu::drawSidebar(Render& render) const {
    GLFWwindow* window = render.windowHandle();
    if (!window) {
        return;
    }

    int windowWidth = 0;
    int windowHeight = 0;
    int framebufferWidth = 0;
    int framebufferHeight = 0;

    glfwGetWindowSize(window, &windowWidth, &windowHeight);
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);

    // Rapporto pixel veri e logici
    const double scale = static_cast<double>(framebufferWidth) / windowWidth;
    const int sidebarWidthPx = static_cast<int>(sidebarWidth_ * scale);

    render.setRegionOrtho(
        0, 0,
        sidebarWidthPx, framebufferHeight,
        sidebarWidth_, windowHeight
    );

    render.drawRect(0.0, 0.0, sidebarWidth_, windowHeight, {0.95f, 0.95f, 0.95f, 1.0f});
    render.drawLine(sidebarWidth_, 0.0, sidebarWidth_, windowHeight, {0.80f, 0.80f, 0.80f, 1.0f}, 5.0f);

    // Disegna tutti i widget
    for (const auto& inputBox : inputBoxes_) {
        inputBox.draw(render);
    }
    for (const auto& button : buttons_) {
        button.draw(render);
    }
}

std::string Menu::getText(Field field) const {
    return inputBoxes_[static_cast<std::size_t>(field)].getText();
}

double Menu::getDouble(Field field) const {
    return std::stod(getText(field));
}

int Menu::getInt(Field field) const {
    return std::stoi(getText(field));
}
