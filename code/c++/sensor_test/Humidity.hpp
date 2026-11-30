/**
 * Author: ECE 2804 Group 3
 * Last modified: 10/01/20
 */

#ifndef _HUMIDITY
#define _HUMIDITY

#define V_OFFSET    2.5
#define Z2          33000
#define Vin         1
#define C1          780000
#define C2          50000
#define C3          7600


class Humidity
{
private:
    float rel_humidity; // relative humidity, RH, %
    const int sample_rate; // sampling rate in Hz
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
    Humidity(int rate);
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
    bool updateHumidity(const float voltage);
    /**
     * Get sampling rate
     * @return sampling rate in Hz
     */
    int getSampleRate() const;
};
#endif