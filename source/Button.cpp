#include "../include/Button.h"

namespace GGE
{

    Button::Button()
    {
    }

    Button::~Button()
    {
    }

    bool Button::isClicked(Point inputPoint)
    {
        return contains(inputPoint) && drawable && drawable->isVisible();
    }

    bool Button::contains(Point inputPoint)
    {
        return position && dimension &&
            inputPoint.x >= position->x - dimension->x / 2 &&
            inputPoint.y >= position->y - dimension->y / 2 &&
            inputPoint.x <= position->x + dimension->x / 2 &&
            inputPoint.y <= position->y + dimension->y / 2;

    }

}
