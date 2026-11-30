#include "Light.hpp"
#include <math.h>

Light::Light() : light(0.0), dark(DARK_DEFAULT)//, timer(SWtimer())
{
}

Light::Light(long rate) : light(0.0), dark(DARK_DEFAULT)//, timer(SWtimer())
{
    //timer.setTime_Hz(rate);
}

bool Light::updateLight(const float voltage)
{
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
/*
bool Light::timeToSample()
{
    return timer.isTimeOver();
}*/