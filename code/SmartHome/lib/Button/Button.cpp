#include "Button.hpp"

Button::Button() : pin(3) , pushed(false)
{
    pinMode(pin, INPUT);
}

Button::Button(int8_t pin) : pin(pin), pushed(false)
{
    pinMode(pin, INPUT);
}

bool Button::isButtonPushed()
{
    return pushed;
}

void Button::update()
{
    if(digitalRead(pin) == HIGH)
    {
        pushed = true;
    }
}

void Button::reset()
{
    pushed = false;
}