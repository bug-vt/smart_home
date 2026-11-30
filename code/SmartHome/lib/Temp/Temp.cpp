#include "Temp.hpp"
#include <math.h>

Temperature::Temperature() : temp(0.0), input_pin(DEFAULT_TEMP_INPUT_PIN)
{
}

Temperature::Temperature(uint8_t input_pin) : temp(0.0)
{
    this->input_pin = input_pin;
}

float Temperature::currentTemp() const
{
    return temp;
}

bool Temperature::updateTemp()
{
    bool valid = false;
    float voltage = analogRead(input_pin) * 5.0 / 1023;
    if (voltage > 0.0 && voltage < 5.0)
    {
        //temperature in kelvin
        float temp_k;
        //voltage to kelvin
        temp_k = (B * T0) / (T0 * log(-(R2 * voltage) / ((voltage - V_in) * R0)) + B);
        //kelvin to fahrenheit
        temp = (temp_k - T_FRZ) * 9 / 5 + 32;
        valid = true;
    }
    return valid;
}

bool Temperature::isHighTemp() const
{
    bool tempHigh = false;
    if (temp > HOT)
        tempHigh = true;

    return tempHigh;
}
