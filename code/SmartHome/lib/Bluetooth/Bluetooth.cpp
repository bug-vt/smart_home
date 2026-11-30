#include "Bluetooth.hpp"


Bluetooth::Bluetooth() : mySerial(SoftwareSerial(DEFAULT_RX, DEFAULT_TX))
{
    mySerial.begin(9600);
}

Bluetooth::Bluetooth(int Rx, int Tx) : mySerial(SoftwareSerial(Rx, Tx))
{
    mySerial.begin(9600);
}

void Bluetooth::sendData(float temp, float humidity, float lightIntensity,
                            int light, int alert, int AC, uint32_t password)
{
    mySerial.print("S");
    mySerial.print(temp);
    mySerial.print(humidity);
    
    if(lightIntensity < 10)
    {
        mySerial.print(0);
    }
    mySerial.print(lightIntensity);
    mySerial.print(light);
    mySerial.print(alert);
    mySerial.print(AC);
    mySerial.print(0);
    mySerial.print(password);
}

bool Bluetooth::dataArrived()
{
    bool ready = false;
    if(mySerial.available())
    {
        ready = true;
    }
    return ready;
}

char Bluetooth::getData()
{
    char data = 0;
    data = mySerial.read();
    return data;
}
