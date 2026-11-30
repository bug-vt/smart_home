/**
 * Author: ECE 2804 Group 3
 * Last modified: 10/01/20
 */

#ifndef _TEMP
#define _TEMP

#define B   3380
#define R0  10000
#define R2  10000
#define T0  298.15
#define T_FRZ 273.15
#define V_in 5
#define HOT 78.0

class Temperature
{
private:
    float temp; //temperature of the surrroudning in Fahrenheit
    const int sample_rate; //sampling rate in Hz
    
public:
    /**
     * default constructor
     * @post set temperature to 0.0 and sampling rate to 1k Hz. 
     */
    Temperature();
    /**
     * Parameterize consturctor
     * @post set temperature to 0.0 and initialize sampling rate using prameter rate.
     */
    Temperature(int rate);
    /**
     * current temperature reading from the sensor.
     * @return temperature in Fahrenheit degree
     */
    float currentTemp() const;
    /**
     * update temperature reading base on voltage from the sensor.
     * Voltage should be converted to the Kelvin using appropriate formula
     * then converted to Fahrenheit degree. (Check Week 4 report)
     * @param voltage : voltage output from the temp sensor
     * @return True if voltage from temp sensor is in range (0,5). False otherwise.
     */
    bool updateTemp(const float voltage);
    /**
     * Check if current temperature is too high
     * @return ture if temp exceed defined threshold
     */
    bool isHighTemp() const;
    /**
     * Get sampling rate
     * @return sampling rate in Hz
     */
    int getSampleRate() const;
}; 

#endif