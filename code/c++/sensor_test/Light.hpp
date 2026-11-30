#ifndef _LIGHT
#define _LIGHT

//#include <SWtimer.hpp>

#define R_2 10000
#define V_in 5
#define R_84K 84000
#define POWER -1.20482
#define DARK_DEFAULT 10

class Light
{
private:
    float light; // light intensity of the surrounding in lux
    float dark;
//    SWtimer timer;

public:
    /**
     * default constructor
     * @post set light intensity to 0.0 and sampling rate to 1 Hz.
     */
    Light();
    /**
     * Parameterize consturctor
     * @post set light intensity to 0.0 and initialize sampling rate using prameter rate.
     */
    Light(long rate);
    /**
     * Update light intensity reading base on the voltage from the sensor.
     * Voltage should be converted to the lux using appropriate formula.
     * Check the week 10 report for more information.
     * @param voltage : voltage output from the photocell
     * @return True if voltage from the photocell is in range (0, 5). False otherwise.
     */
    bool updateLight(const float voltage);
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
     * Check if it is time to take another sample from sensor
     * @return true if timer is over. False otherwise.
     */
    bool timeToSample();

};

#endif