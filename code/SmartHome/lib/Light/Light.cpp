#include "Light.hpp"
#include <math.h>

Light::Light() : light(0.0), dark(DARK_DEFAULT), input_pin(DEFAULT_LIGHT_INPUT_PIN), output_pin(DEFAULT_LIGHT_OUTPUT_PIN)
{
    pinMode(output_pin, OUTPUT);
}

Light::Light(int input_pin, int output_pin, long rate = 1) : light(0.0), dark(DARK_DEFAULT)
{
    this->input_pin = input_pin;
    this->output_pin = output_pin;
    pinMode(output_pin, OUTPUT);
}

float Light::getLightIntensity() const
{
    return light;
}

bool Light::updateLight()
{
    float voltage = analogRead(input_pin)*5.0/1023;
    bool valid = false;
    if (voltage > 0.0 && voltage < 5.0)
    {
        light = pow((- (R_2*voltage)/(R_84K*(voltage-V_in))), POWER);
        valid = true;
    }
    return valid;
}

bool Light::isDark() const
{
    bool isDark = false;
    if(light < dark)
    {
        isDark = true;
    }
    return isDark;
}

bool Light::setDark(const float lux)
{
    bool valid = false;
    if(lux > 0.1 && lux < 1000)
    {
        dark = lux;
        valid = true;
    }
    return valid;
}

int Light::outputPin() const
{
    return output_pin;
}