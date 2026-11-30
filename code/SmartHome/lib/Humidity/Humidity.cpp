#include "Humidity.hpp"
#include <math.h>

Humidity::Humidity() : rel_humidity(0.0), input_pin(DEFAULT_HUM_INPUT_PIN),timer(SWtimer())
{
}

Humidity::Humidity(uint8_t input_pin, long rate) : rel_humidity(0.0), timer(SWtimer())
{
    this->input_pin = input_pin;
    timer.setTime_Hz(rate);
}

float Humidity::currentHumidity() const
{
    return rel_humidity;
}

bool Humidity::updateHumidity()
{
    bool valid = true;
    float voltage = analogRead(input_pin) * 5.0 / 1023;
    //case 1
    if(voltage >= 0.645+V_OFFSET && voltage <= 1+V_OFFSET)
    {
        rel_humidity = 25.183 * pow(20, (Z2*(voltage-V_OFFSET))/((voltage-V_OFFSET-Vin)*C1)) + 29;
    }
    //case 2
    else if(voltage >= 0.233+V_OFFSET && voltage < 0.645+V_OFFSET)
    {
        rel_humidity = 36.411 * pow(20, (Z2*(voltage-V_OFFSET))/((voltage-V_OFFSET-Vin)*C2)) + 49;
    }
    //case 3
    else if(voltage >= 0.04+V_OFFSET && voltage < 0.233+V_OFFSET)
    {
        rel_humidity = 51.509 * pow(20, (Z2*(voltage-V_OFFSET))/((voltage-V_OFFSET-Vin)*C3)) + 69;
    }
    //invalid voltage
    else
    {
        valid = false;
    }
    
    return valid;
}

bool Humidity::timeToSample()
{
    return timer.isTimeOver();
}