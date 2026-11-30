#include <Arduino.h>
#include <Password.hpp>
#include <Temp.hpp>
#include <Humidity.hpp>
#include <OLED.hpp>
#include <SWtimer.hpp>
#include <Bluetooth.hpp>
#include <Light.hpp>
#include <Alert.hpp>
#include <Control.hpp>
#include <Button.hpp>

Temperature tempSensor;
Humidity humSensor(1);
Light NightLight;
OLED oled;
Bluetooth bluetooth;
Alert alert;
Control control;
SWtimer timer;
Password password;
Button button1(4);
Button button2(5);
SWtimer button_timer;

int alertControl;
int lightControl;
int AC_control;

void setup()
{
  //Serial.begin(115200);
  oled.init();
}

void loop()
{
  if (humSensor.timeToSample())
  {
    humSensor.updateHumidity();
  }
  if (bluetooth.dataArrived())
  {
    control.storeData(bluetooth.getData());
  }

  if (timer.isTimeOver())
  {
    tempSensor.updateTemp();
    //oled
    oled.update(tempSensor.currentTemp(), humSensor.currentHumidity(), control.getACtemp(), AC_control);
    //control
    control.processData();
    //air condition
    AC_control = control.updateAC(tempSensor.currentTemp());
    //light
    NightLight.setDark(control.getLightThreshold());
    NightLight.updateLight();
    lightControl = control.updateNightLight(NightLight.isDark(), NightLight.outputPin());
    //intruder alert
    alertControl = control.updateAlert(alert.intruderDetected(), tempSensor.isHighTemp(), alert.outputPin());

    //bluetooth
    bluetooth.sendData(tempSensor.currentTemp(), humSensor.currentHumidity(), NightLight.getLightIntensity(),
                       lightControl, alertControl, AC_control, password.encryptedPassword());
  }
  //chaning OLED screen
  button1.update();
  button2.update();
  if (button_timer.isTimeOver())
  {
    if (oled.isHomeScreen())
    {
      if (button2.isButtonPushed())
      {
        oled.passwordScreen(password);
      }
    }
    else
    {
      if (button1.isButtonPushed())
      {
        oled.selectNewPassword();
        oled.saveNewPassword(password);
        oled.homeScreen();
      }
      if (button2.isButtonPushed())
      {
        oled.homeScreen();
      }
    }
    button1.reset();
    button2.reset();
  }
}
