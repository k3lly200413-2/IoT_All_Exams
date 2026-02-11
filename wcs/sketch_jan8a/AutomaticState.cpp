#include "HardwareSerial.h"
#include "AutomaticState.h"
#include <Arduino.h>


AutomaticState::AutomaticState(
  Servo &servo,
  LiquidCrystal_I2C &lcdRef)
: GenericState(servo, lcdRef)
{
}

AutomaticState::~AutomaticState() {}

void AutomaticState::enterState() {
  clearLCD();
  Serial.println("esp32/state_change_update Entered_Automatic_State");
  writeOnDisplay("Automatic Mode", String(servoRead()).c_str());
  Serial.flush();
  changeMotorOpenness(servoRead());                                     // To print to the Site correct opennes
}

GenericState *AutomaticState::update(String data_read) {

  if (data_read == "F") {
    openMotor();
  } 
  else if (data_read == "H") {
    changeMotorOpenness(45);
  }
  else if (data_read == "C")
  {
    closeMotor();
  }

  return this;
}

void AutomaticState::exitState() {
}
