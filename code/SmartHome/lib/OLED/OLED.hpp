#ifndef _OLED
#define _OLED
#include <Arduino.h>

#include <Wire.h> //i2C
/**
 * OLED display library
 */
#include <Adafruit_I2CDevice.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_WIDTH 128
#define OLED_HIGHT 64
#define DEFAULT_NOISE_PIN 3

class Password; // forward declaration of Password class

class OLED
{
private:
    Adafruit_SSD1306 oled;
    float temp;
    float humidity;
    int ACtemp;
    int8_t screen;
    uint16_t newPassword;
    uint8_t noise_pin; // noise that would be use for random seed

    void displayTemp(int y);
    void displayHumidity(int y);
    void displayAC(int y);
    void display();
    void changePassword();

public:
    /**
    * default constrcutor
    * @post initialize oled display. set temperature and humidity to 0.
    */
    OLED();
    /**
     * Initialize display.
     */
    void init();
    /**
     * Display most up to date temperature, humidity, AC setting to the display.
     */
    void update(float temp, float humidity, int ACtemp, int AC_status);
    /**
     * Go to password screen
     */
    void passwordScreen(Password& p);
    /**
     * Go to home screen
     */
    void homeScreen();
    /**
     * Check if current screen is home screen
     */
    bool isHomeScreen();
    /**
     * Randomly select 4 digit password
     */
    void selectNewPassword();
    /**
     * Save new password
     */
    void saveNewPassword(Password& p);
};
#endif