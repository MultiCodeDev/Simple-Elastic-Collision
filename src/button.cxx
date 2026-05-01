#include "button.h"
#include "constants.h"

Button::Button()
{
    isClicked = false;
    color = GRAY;
}

void Button::setPosition(Vector2 pos)
{
    position = pos;
}

void Button::setClicked(bool val)
{
    isClicked = val;
}

Vector2 Button::getPosition() const {
    return position;
}

void Button::setColor(Color color) {
    this->color = color;
}

void Button::drawSelf()
{
    DrawCircleV(position, RADIO_BUTTON_RADIUS, color);
    if (isClicked) {
        DrawCircleV(position, RADIO_BUTTON_RADIUS / 2, PURPLE);
    }
}
