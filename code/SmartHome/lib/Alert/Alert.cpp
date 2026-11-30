#include "Alert.hpp"

Alert::Alert() : input_pin(DEFAULT_ALERT_INPUT_PIN), output_pin(DEFAULT_ALERT_OUTPUT_PIN)
{
    pinMode(input_pin, INPUT);
    pinMode(output_pin, OUTPUT);
}

Alert::Alert(int input_pin, int output_pin) : input_pin(input_pin), output_pin(output_pin)
{
    pinMode(input_pin, INPUT);
    pinMode(output_pin, OUTPUT);
}

bool Alert::intruderDetected()
{
    return digitalRead(input_pin) == HIGH;
}

int Alert::outputPin()
{
    return output_pin;
}