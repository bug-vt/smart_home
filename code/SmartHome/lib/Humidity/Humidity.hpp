/**
 * Author: ECE 2804 Group 3
 * Last modified: 10/01/20
 */

#ifndef _HUMIDITY
#define _HUMIDITY

#include <SWtimer.hpp>

#define V_OFFSET    2.5
#define Z2          33000
#define Vin         1
#define C1          780000
#define C2          50000
#define C3          7600

#define DEFAULT_HUM_INPUT_PIN 1

class Humidity
{
private:
    float rel_humidity; // relative humidity, RH, %
    uint8_t input_pin;
    SWtimer timer; // sampling rate in Hz
public:
    /**
     * default construcotr
     * @post set RH to 0 and sampling rate to 1K Hz.
     */
    Humidity();
    /**
     * Parameterize consturctor
     * @post set RH to 0.0 and initialize sampling rate using parameter rate.
     */
    Humidity(uint8_t input_pin, long rate = 1000);
    /**
     * current RH reading from the sensor.
     * @return RH humidity %
     */
    float currentHumidity() const;
    /**
     * update RH reading base on the amplitude from the sensor.
     * Voltage should be converted to the corresponding RH value
     * using appropriate formula from Week 5 report.
     * @param voltage : voltage output from the RH sensor
     * @return True if voltage from RH sensor is in range (2.5, 3.5). False otherwise.
     */
    bool updateHumidity();
    /**
     * Check if it is time to take another sample from sensor
     * @return true if timer is over. False otherwise.
     */
    bool timeToSample();
};
#endif