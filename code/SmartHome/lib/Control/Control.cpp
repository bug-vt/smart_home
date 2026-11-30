#include "Control.hpp"

Control::Control() : AC(true), NightLight(true), Alert(true),
                     ACtemp(DEFAULT_AC_TEMP), LightThreshold(DEFAULT_LIGHT_THRESHOLD), 
                     queue(Queue()), AC_Pin(DEFAULT_AC_OUTPUT_PIN),
                     warning_pin(DEFAULT_WARNING_PIN)

{
    pinMode(AC_Pin, OUTPUT);
    pinMode(warning_pin, OUTPUT);
}

void Control::storeData(char data)
{
    queue.enqueue(data);
}

void Control::processData()
{
    char control = 0;
    if (!queue.isEmpty())
    {
        control = queue.peek();
        queue.dequeue();

        switch (control)
        {
        case 'T':
            if (AC)
            {
                ACtemp = (int)((queue.peek() - '0') * 10);
                //Serial.println(queue.peek());
                queue.dequeue();
                ACtemp += (int)(queue.peek() - '0');
                //Serial.println(queue.peek());
                queue.dequeue();
            }
            break;
        case 'L':
            if (NightLight)
            {
                LightThreshold = (int)((queue.peek() - '0') * 10);
                queue.dequeue();
                LightThreshold += (int)(queue.peek() - '0');
                queue.dequeue();
            }
            break;
        case '0':
            AC = true;
            break;
        case '1':
            AC = false;
            break;
        case '2':
            Alert = true;
            break;
        case '3':
            Alert = false;
            break;
        case '4':
            NightLight = true;
            break;
        case '5':
            NightLight = false;
            break;
        default:
            break;
        }
    }
}

int Control::getACtemp()
{
    return ACtemp;
}

int Control::getLightThreshold()
{
    return LightThreshold;
}

int Control::updateAC(float currentTemp)
{
    int status = 0;
    AC_control(false);
    if (AC)
    {
        if ((int)currentTemp > ACtemp)
        {
            status = 2;
            AC_control(true);
        }
        else
        {
            status = 1;
            AC_control(false);
        }
    }
    return status;
}

void Control::AC_control(bool command)
{
    if (command)
    {
        digitalWrite(AC_Pin, HIGH);
    }
    else
    {
        digitalWrite(AC_Pin, LOW);
    }
}

int Control::updateAlert(bool detection, bool highTemp, int outputPin)
{
    int status = 0;
    analogWrite(outputPin, 0);
    digitalWrite(warning_pin, LOW);
    if (Alert)
    {
        if (detection && highTemp)
        {
            status = 4;
            analogWrite(outputPin, 255);
            digitalWrite(warning_pin, HIGH);
        }
        else if (detection)
        {
            status = 2;
            analogWrite(outputPin, 150);
            digitalWrite(warning_pin, HIGH);
        }
        else if (highTemp)
        {
            status = 3;
            analogWrite(outputPin, 50);
            digitalWrite(warning_pin, HIGH);
        }
        else
        {
            status = 1;
        }
    }
    return status;
}

int Control::updateNightLight(bool dark, int outputPin)
{
    int status = 0;
    digitalWrite(outputPin, LOW);
    if (NightLight)
    {
        if (dark)
        {
            status = 2;
            digitalWrite(outputPin, HIGH);
        }
        else
        {
            status = 1;
        }
    }
    return status;
}