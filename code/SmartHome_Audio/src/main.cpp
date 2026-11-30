#include <Arduino.h>
#include <Audio.hpp>

Audio audio;
SWtimer timer;

void setup()
{
  timer.setTime_milli(100);
}

void loop()
{
  if (timer.isTimeOver())
  {
    if (audio.alert_type() == HIGH_TEMP)
    {
      audio.highTempAlert();
    }
    else if (audio.alert_type() == INTRUDER)
    {
      audio.intruderAlert();
    }
    else if (audio.alert_type() == BOTH)
    {
      audio.highTemp_and_Intruder();
    }
  }
}