#include "Humidity.hpp"
#include <math.h>

Humidity::Humidity() : rel_humidity(0.0), sample_rate(1000)
{
}

Humidity::Humidity(int rate) : rel_humidity(0.0), sample_rate(rate)
{
}

float Humidity::currentHumidity() const
{
    return rel_humidity;
}

bool Humidity::updateHumidity(const float voltage)
{
    bool valid = true;
    if(voltage >= 0.645+V_OFFSET && voltage <= 1+V_OFFSET)
    {
        rel_humidity = 25.183 * pow(20, (Z2*(voltage-V_OFFSET))/((voltage-V_OFFSET-Vin)*C1)) + 29;
    }
    else if(voltage >= 0.233+V_OFFSET && voltage < 0.645+V_OFFSET)
    {
        rel_humidity = 36.411 * pow(20, (Z2*(voltage-V_OFFSET))/((voltage-V_OFFSET-Vin)*C2)) + 49;
    }
    else if(voltage >= 0.04+V_OFFSET && voltage < 0.233+V_OFFSET)
    {
        rel_humidity = 51.509 * pow(20, (Z2*(voltage-V_OFFSET))/((voltage-V_OFFSET-Vin)*C3)) + 69;
    }
    else
    {
        valid = false;
    }
    
    return valid;
}

int Humidity::getSampleRate() const
{
    return sample_rate;
}