#include "ui/InputBox.h"
#include "math/Vec2.h"
#include "render/Render2D.h"
#include "render/Color.h"


namespace {
const double textScale = 2.0;
const double padding = 10.0;
}

InputBox::InputBox(std::string label, std::string initialText, InputBoxTypes type, const Rect& bounds)
    : label_(std::move(label)), text_(std::move(initialText)), type_(type), bounds_(bounds) {}

void InputBox::appendChar(unsigned int codepoint) {
    // Not supported outside this range, see TextRender
    if (codepoint < 32 || codepoint > 126 || text_.size() >= MaxLength) {
        return;
    }
    const char c = static_cast<char>(codepoint);
    if (type_ != InputBoxTypes::String) {
        const bool isDigit = c >= '0' && c <= '9';
        const bool isMinus = c == '-';
        const bool isPoint = c == '.' && type_ == InputBoxTypes::Double;
        if (!isDigit && !isMinus && !isPoint) {
            return;
        }
    }
    text_ += c;
}

void InputBox::backspace() {
    if (!text_.empty()) {
        text_.pop_back();
    }
}

void InputBox::draw(const Render2D& render, double time) const {
    const double textHeight = render.measureTextHeight(textScale);

    if (!label_.empty()) {
        render.drawText(label_, Vec2{bounds_.x, bounds_.y - textHeight - 4.0}, Color(0.30f, 0.30f, 0.30f), textScale);
    }

    render.drawRect(bounds_, Color(1.0f, 1.0f, 1.0f));
    render.drawRectOutline(bounds_, focused_ ? Color(0.15f, 0.50f, 0.80f) : Color(0.75f, 0.75f, 0.75f));

    std::string shown = text_;
    if (focused_) {
        if (static_cast<int>(time * 2) % 2 == 0) shown += '|';
        else shown += " ";
    }

    // se il testo non ci sta, mostra la parte finale
    const double charWidth = (TextRender::glyphWidth + TextRender::glyphSpacing) * textScale;
    const double usable = bounds_.w - padding * 2.0;
    const std::size_t maxChars = usable > 0.0 ? static_cast<std::size_t>(usable / charWidth) : 0;
    if (shown.size() > maxChars) {
        shown.erase(0, shown.size() - maxChars);
    }

    render.drawText(shown, Vec2{bounds_.x + padding, bounds_.y + (bounds_.h - textHeight) * 0.5}, Color(0.10f, 0.10f, 0.10f), textScale);
}
