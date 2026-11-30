#include "SWtimer.hpp"

SWtimer::SWtimer() : start(0), current(0), time(1000), scale(MILLI), mode(PERIODIC)
{
}

bool SWtimer::isTimeOver()
{
    bool over = false;
    switch (scale)
    {
    case MICRO:
        current = long(micros());
        break;
    case MILLI:
        current = long(millis());
        break;
    }
    if(current - start > time)
    {
        if(mode == PERIODIC)
        {
            ResetTimer();
        }
        over = true;
    }
    return over;
}

void SWtimer::setTime(long num)
{
    scale = MILLI;
    time = num*1000;
}

void SWtimer::setTime_Hz(long num)
{
    scale = MICRO;
    time = 1/num * 10e6;
}

void SWtimer::setTime_milli(long num)
{
    scale = MILLI;
    time = num;
}

void SWtimer::setTime_micro(long num)
{
    scale = MICRO;
    time = num;
}

void SWtimer::ResetTimer()
{
    switch (scale)
    {
    case MICRO:
        start = long(micros());
        break;
    case MILLI:
        start = long(millis());
        break;
    }
}

void SWtimer::setMode(SWtimer_mode mode)
{
    this->mode = mode;
}

SWtimer_scale SWtimer::getScale() const
{
    return scale;
}

SWtimer_mode SWtimer::getMode() const
{
    return mode;
}