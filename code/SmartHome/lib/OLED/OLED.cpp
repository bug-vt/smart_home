#include "OLED.hpp"
#include "Password.hpp"

OLED::OLED() : oled(Adafruit_SSD1306(OLED_WIDTH, OLED_HIGHT, &Wire, -1)),
               temp(0), humidity(0), ACtemp(75), screen(0), newPassword(3752),
               noise_pin(3)
{
}

void OLED::init()
{
    oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    delay(2000);
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(WHITE);
    oled.setCursor(0, 10);

    randomSeed(analogRead(noise_pin));
}

void OLED::update(float temp, float humidity, int ACtemp, int AC_status)
{
    if (isHomeScreen())
    {
        this->temp = temp;
        this->humidity = humidity;
        if (AC_status != 0)
        {
            this->ACtemp = ACtemp;
        }
        else
        {
            this->ACtemp = -1;
        }
        display();
    }
    else
    {
        changePassword();
    }
}

void OLED::changePassword()
{
    oled.clearDisplay();
    oled.setCursor(0, 5);
    oled.print("Password: ");
    oled.setCursor(0, 20);
    oled.print(newPassword);

    oled.setCursor(0, 50);
    oled.print("NEW");
    oled.setCursor(100, 50);
    oled.print("BACK");
    oled.display();
}

void OLED::display()
{
    oled.clearDisplay();
    displayTemp(20);
    displayHumidity(40);
    displayAC(5);
    oled.setCursor(75, 55);
    oled.print("PASSWORD");
    oled.display();
}

void OLED::displayTemp(int y)
{
    oled.setCursor(0, y);
    oled.print("Temperature: ");
    oled.setCursor(75, y);
    oled.print(temp);
    oled.setCursor(110, y);
    oled.print("F");
}

void OLED::displayHumidity(int y)
{
    oled.setCursor(0, y);
    oled.print("Humidity: ");
    oled.setCursor(75, y);
    oled.print(humidity);
    oled.setCursor(110, y);
    oled.print("%");
}

void OLED::displayAC(int y)
{
    oled.setCursor(0, y);
    oled.print("AC setting: ");
    oled.setCursor(75, y);
    if (ACtemp != -1)
    {
        oled.print(ACtemp);
        oled.setCursor(95, y);
        oled.print("F");
    }
    else
    {
        oled.print("OFF");
    }
}

void OLED::passwordScreen(Password &p)
{
    newPassword = p.password;
    screen = 1;
}

void OLED::homeScreen()
{
    screen = 0;
}

bool OLED::isHomeScreen()
{
    return screen == 0;
}

void OLED::selectNewPassword()
{
    newPassword = random(1000, 9999);
}

void OLED::saveNewPassword(Password &p)
{
    p.setPassword(newPassword);
}