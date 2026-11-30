#include "Temp.hpp"
#include <math.h>

Temperature::Temperature() : temp(0.0), sample_rate(1000)
{
}

Temperature::Temperature(int rate) : temp(0.0), sample_rate(rate)
{
}

float Temperature::currentTemp() const
{
    return temp;
}

bool Temperature::updateTemp(float voltage)
{
    bool valid = false;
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

int Temperature::getSampleRate() const
{
    return sample_rate;
}