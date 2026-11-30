#ifndef _SWTIMER
#define _SWTIMER

#include <Arduino.h>
enum SWtimer_scale {MICRO, MILLI};
enum SWtimer_mode {ONE_SHOT, PERIODIC};

class SWtimer
{
private:
    long start;
    long current;
    long time;
    SWtimer_scale scale;
    SWtimer_mode mode;
public:
    SWtimer();
    bool isTimeOver();
    void setTime_milli(long num);
    void setTime_micro(long num);
    void setTime(long num);
    void setTime_Hz(long num);
    void ResetTimer();
    void setMode(SWtimer_mode mode);
    SWtimer_scale getScale() const;
    SWtimer_mode getMode() const;
};
#endif