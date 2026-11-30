#ifndef _BUTTON
#define _BUTTON

#include <Arduino.h>

class Button
{
private:
    int8_t pin;
    bool pushed;

public:
    /**
     * Default constructor
     */
    Button();
    /**
     * Parameterize constructor
     */
    Button(int8_t pin);
    /**
     * Check if button got pushed
     */
    bool isButtonPushed();
    /**
     * Mark the button as push if button was pusehd
     */
    void update();
    /**
     * Mark button as un-pushed
     */
    void reset();
};
#endif