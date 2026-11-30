#ifndef _Bluetooth
#define _Bluetooth

#include <Arduino.h>
#include <SoftwareSerial.h>
#include <SWtimer.hpp>

#define DEFAULT_RX 12
#define DEFAULT_TX 13

class Bluetooth
{
private:
    SoftwareSerial mySerial;

public:
    /**
     * Default constructor
     * set Rx pin to 12 and Tx pin to 13. And timer should be set to default.
     */
    Bluetooth();
    /**
     * Parameterized constructor
     * @param Rx : Receving data pin
     * @param Tx : Transmitting data pin
     */
    Bluetooth(int Rx, int Tx);
    /**
     * Transmit temperature and humidity data from the sensors
     * @param temp : temperature reading
     * @param humidity : relative humidity reading
     */
    void sendData(float temp, float humidity, float lightIntensity,
                    int light, int alert, int AC, uint32_t password);
    /**
     * Check for incoming data from other device
     * @return True if there is/are avaiable incoming data. False otherwise.
     */
    bool dataArrived();
    /**
     * Receive one Byte of data from other device.
     */
    char getData();
};
#endif