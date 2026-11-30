#ifndef _PASSWORD
#define _PASSWORD

#include <Arduino.h>
#include <math.h>
//include for friend
#include <Wire.h>
#include <Adafruit_I2CDevice.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OLED.hpp>

class Password
{
private:
    uint16_t password;
    uint16_t key;
    uint32_t prime;

    bool isPrime(uint16_t newPassword);
    void setPrime();
    void setPassword(uint16_t newPassword);

public:
    /**
     * Default constructor
     */
    Password();
    /**
     * Get encrypted password
     */
    uint32_t encryptedPassword();
    /**
     * friend function. See OLED for detail.
     */
    friend void OLED::passwordScreen(Password &);
    friend void OLED::saveNewPassword(Password &);
};
#endif