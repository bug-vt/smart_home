#include "AUDIO.hpp"

Audio::Audio() : voice(Talkie()), timer(SWtimer()), alert_input_pin(DEFAULT_ALERT_INPUT_PIN)
{
    timer.setMode(ONE_SHOT);
    timer.setTime(3);
}
Audio::Audio(int pin) : voice(Talkie()), timer(SWtimer()), alert_input_pin(pin)
{
    timer.setMode(ONE_SHOT);
    timer.setTime(3);
}

void Audio::highTempAlert()
{
    if (!timer.isTimeOver())
    {
        //tone(SPEAKER_PIN, 600, 600);
    }
    else
    {
        voice.say(sp2_HIGH);
        voice.say(sp2_TEMPERATURE);
        voice.say(sp2_ALERT);
        timer.ResetTimer();
    }
}

void Audio::intruderAlert()
{
    if (!timer.isTimeOver())
    {
        //tone(SPEAKER_PIN, 400, 600);
    }
    else
    {
        voice.say(sp2_INTRUDER);
        voice.say(sp2_ALERT);
        timer.ResetTimer();
    }
}

void Audio::highTemp_and_Intruder()
{
    if (!timer.isTimeOver())
    {
        //tone(SPEAKER_PIN, 400, 600);
    }
    else
    {
        voice.say(sp2_HIGH);
        voice.say(sp2_TEMPERATURE);
        voice.say(sp2_AND);
        voice.say(sp2_INTRUDER);
        voice.say(sp2_ALERT);
        timer.ResetTimer();
    }
}

AlertInput Audio::alert_type()
{
    float input = analogRead(alert_input_pin) * 5.0 / 1023;
    if (input > 4.5)
    {
        return BOTH;
    }
    else if (input > 2.5)
    {
        return INTRUDER;
    }
    else if (input > 0.5)
    {
        return HIGH_TEMP;
    }
    else
    {
        return NONE;
    }
}