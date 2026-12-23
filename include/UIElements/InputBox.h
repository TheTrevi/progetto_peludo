#include <cstddef>
#include <string>
#include "OpenGl/Render.h"

enum class InputBoxTypes {
    String,
    Integer,
    Double,
};

class InputBox {
public:
    InputBox(std::string label, std::string initialText, InputBoxTypes type, double x, double y, double w, double h);

    bool inside(double x, double y) const;
    void setFocused(bool focused) {this->focused = focused;};
    bool isFocused() const {return focused;};

    void appendChar(unsigned int caracter) {text += caracter;};
    void backspace() {text = text.substr(0,text.length()-1);};

    void draw(Render& render) const;
    void changeRect(double x, double y, double w, double h);

    const std::string getText() const {return text;};
    void changeText(std::string newStr) {text = newStr;};

private:
    static constexpr std::size_t MaxLength = 200;

    std::string label;
    std::string text;
    InputBoxTypes type;
    double x, y, w, h;
    bool focused = false;
    double scale = 2.0;
};
