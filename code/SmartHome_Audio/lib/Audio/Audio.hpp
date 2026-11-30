#ifndef _AUDIO
#define _AUDIO

#include <Talkie.h>
#include <Vocab_US_Large.h>
#include <Arduino.h>
#include <SWtimer.hpp>

#define SPEAKER_PIN 3
#define DEFAULT_ALERT_INPUT_PIN 1
enum AlertInput {NONE, INTRUDER, HIGH_TEMP, BOTH};

class Audio
{
private:
    Talkie voice;
    SWtimer timer;
    int alert_input_pin;
public:
    /**
     * Default constructor
     */
    Audio();
    /**
     * Parameterized construcotr
     */
    Audio(int pin);
    /**
     * Produce temperature alert sound
     */
    void highTempAlert();
    /**
     * Produce intruder alert sound
     */
    void intruderAlert();
    /**
     * Produce high temperature and intruder sound
     */
    void highTemp_and_Intruder();
    /**
     * Determine the alert type
     */
    AlertInput alert_type();

};

#endif