#ifndef INPUT_BOX_H
#define INPUT_BOX_H

#include "math/Rect.h"
#include <string>

class Render2D;

enum class InputBoxTypes { String, Integer, Double };

class InputBox {
public:
    InputBox(std::string label, std::string initialText, InputBoxTypes type, const Rect& bounds);

    bool contains(double px, double py) const { return bounds_.contains(px, py); }
    void setBounds(const Rect& bounds) { bounds_ = bounds; }
    void setFocused(bool focused) { focused_ = focused; }

    void appendChar(unsigned int codepoint);
    void backspace();

    const std::string& getText() const { return text_; }
    void changeText(const std::string& text) { text_ = text; }

    // time serve per far lampeggiare il cursore
    void draw(const Render2D& render, double time) const;

private:
    static constexpr std::size_t MaxLength = 200;

    std::string label_;
    std::string text_;
    InputBoxTypes type_;
    Rect bounds_;
    bool focused_ = false;
};

#endif
