#include "HardwareSerial.h"
#include "Servo.h"
#include "NOT_AVAILABLE.h"
#include <Arduino.h>
#include "pinFile.h"
#include "GenericState.h"


NotAvailableState::NotAvailableState(
  Servo &servo,
  LiquidCrystal_I2C &lcdRef
)
: GenericState(servo, lcdRef)
{
  this->previousState = previousState;

}

NotAvailableState::~NotAvailableState()
{}

void NotAvailableState::enterState()
{
  clearLCD();
  Serial.println("esp32/state_change_update Entered_Disconected_State");
  writeOnDisplay("UNCONNECTED", String(servoRead()).c_str());
  openMotor();
}

GenericState* NotAvailableState::update(String data)
{
  if (data == "R")
  {
    GenericState* returnState = getPreviousState();
    if (returnState != nullptr)
    {
      return returnState;
    }
  }
  return this;
}

void NotAvailableState::exitState()
{
  // Serial.println("Returned Available");
}


void NotAvailableState::setPreviousState(GenericState* previousState)
{
  this->previousState = previousState;
}

GenericState* NotAvailableState::getPreviousState()
{
  return this->previousState;
}
