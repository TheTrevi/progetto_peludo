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

    bool contains(double x, double y) const;
    void setFocused(bool focused);
    bool isFocused() const;

    void appendChar(unsigned int caracter);
    void backspace();

    void draw(Render& render) const;
    void changeRect(double x, double y, double w, double h);

    const std::string getText() const;
    void changeText(std::string newStr);

private:
    static constexpr std::size_t MaxLength = 200;

    std::string label;
    std::string text;
    InputBoxTypes type;
    double x, y, w, h;
    bool focused = false;
};
