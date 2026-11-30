#ifndef _LIGHT
#define _LIGHT

#include <SWtimer.hpp>

#define R_2 10000
#define V_in 5
#define R_84K 84000
#define POWER -1.20482
#define DARK_DEFAULT 10
#define DEFAULT_LIGHT_INPUT_PIN 2
#define DEFAULT_LIGHT_OUTPUT_PIN 7

class Light
{
private:
    float light; // light intensity of the surrounding in lux
    float dark; // dark threshold
    int input_pin;
    int output_pin;

public:
    /**
     * default constructor
     * @post set light intensity to 0.0 and sampling rate to 1 Hz.
     */
    Light();
    /**
     * Parameterized constructor
     * @post set light intensity to 0.0 and initialize sampling rate using prameter rate.
     */
    Light(int input_pin, int output_pin, long rate);
    /**
     * Get current light intensity of the room.
     * @return light intensity in lux. 
     */
    float getLightIntensity() const;
    /**
     * Update light intensity reading base on the voltage from the sensor.
     * Voltage should be converted to the lux using appropriate formula.
     * Check the week 10 report for more information.
     * Note that this method implitcitly uses the voltage output from the photocell.
     * @return True if voltage from the photocell is in range (0, 5). False otherwise.
     */
    bool updateLight();
    /**
     * Check if current surrounding is dark.
     * @return true if surrounding light intensity is lower than the dark threshold
     */
    bool isDark() const;
    /**
     * set the dark threshold value
     * @return true if input lux is in range (0.1 1000). False otherwise.
     */
    bool setDark(const float lux);
    /**
     * Get the output pin number of the light source.
     * @return output pin number of the light source.
     */
    int outputPin() const;

};
#endif