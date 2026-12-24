#include "UIElements/InputBox.h"
#include "OpenGl/Render.h"
#include "Vec2.h"

InputBox::InputBox(std::string label, std::string initialText,InputBoxTypes type, double x, double y, double w, double h) {
  this->label = label;
  this->text = initialText;
  this->type = type;
  this->x = x;
  this->y = y;
  this->w = w;
  this->h = h;
}

bool InputBox::inside(double px, double py) const {
  return px >= x && px <= x + w && py >= y && py <= y + h;
}


void InputBox::draw(Render &render) const {

    const auto window = render.windowHandle();
    if (!window) {
        return;
    }
    const double textHeight = render.measureTextHeight(scale);


    // Etichetta sopra la casella
    if (!label.empty()) {
      const float paddingBottom = 4.0f;
      render.drawText(label, {x, y - textHeight - paddingBottom}, Color{0.30f, 0.30f, 0.35f, 1.0f}, scale);
    }

    render.drawRect({x, y}, w, h, Color{1.0f,1.0f,1.0f,1.0f});

    // Bordo blue
    if (focused) {
        render.drawRectOutline({x, y}, w, h, Color{0.15f, 0.45f, 0.85f,1.0f});
    } else render.drawRectOutline({x, y}, w, h, Color{0.75f, 0.75f, 0.75f, 1.0f});


    // Taglio del testo se eccede la larghezza della casella
    const double charLenght =(TextRender::glyphWidth + TextRender::glyphSpacing) * scale;

    const float padding = 10.0f;
    const double usableWidth = w - padding * 2.0f;

    size_t maxChars = 0;
    if (usableWidth > 0.0) {
      maxChars = static_cast<size_t>(usableWidth / charLenght);
    }

    std::string shown = text;
    if (focused){
        const bool showCursor = (static_cast<int>(render.getTime() * 2) % 2) == 0;
            if (showCursor) {
                shown += "|";
            }
    }

    if (maxChars == 0) {
      shown.clear();
    } else if (shown.size() > maxChars) {
      shown = shown.substr(shown.size() - maxChars);
    }

    const double textY = y + (h - textHeight) * 0.5;
    render.drawText(shown, {x + padding, textY}, Color{0.10f, 0.10f, 0.10f, 1.0f}, scale);
}



void InputBox::changeRect(double px, double py, double pw, double ph) {
  x = px;
  y = py;
  w = pw;
  h = ph;
}
