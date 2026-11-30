#ifndef _ALERT
#define _ALERT

#include <Arduino.h>

#define DEFAULT_ALERT_INPUT_PIN 6
#define DEFAULT_ALERT_OUTPUT_PIN 9

class Alert
{
private:
    int input_pin;
    int output_pin;
public:
    /**
     * Default constructor
     */
    Alert();
    /**
     * Parameterized constructor
     */
    Alert(int input_pin, int output_pin);
    /**
     * check for signal from the assigned input pin
     */
    bool intruderDetected();
    /**
     * Inform output pin of the alert system.
     */
    int outputPin();

};
#endif