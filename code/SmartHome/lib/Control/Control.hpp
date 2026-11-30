#ifndef _CONTROL
#define _CONTROL

#include <Queue.hpp>
#include <Arduino.h>

#define DEFAULT_AC_OUTPUT_PIN 8
#define DEFAULT_AC_TEMP 80
#define DEFAULT_LIGHT_THRESHOLD 10
#define DEFAULT_WARNING_PIN 11

class Control
{
private:
    bool AC;
    bool NightLight;
    bool Alert;
    int ACtemp;
    uint8_t LightThreshold;
    Queue queue;
    int AC_Pin;
    uint8_t warning_pin;

    void AC_control(bool command);

public:
    /**
     * Default constructor
     */
    Control();
    /**
     * Store data to Queue
     */
    void storeData(char data);
    /**
     * Process data inside the queue. Detail can be found insdie the final report.
     */
    void processData();
    /**
     * Get AC temperature setting
     */
    int getACtemp();
    /**
     * Get light threshold setting
     */
    int getLightThreshold();
    /**
     * Activate or deactivate the AC
     */
    int updateAC(float currentTemp);
    /**
     * Activate or deactivate the alert
     */
    int updateAlert(bool detection, bool highTemp, int outputPin);
    /**
     * Activate or deactivate the night light
     */
    int updateNightLight(bool dark, int outputPin);
};
#endif