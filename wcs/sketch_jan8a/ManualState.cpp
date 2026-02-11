#include "HardwareSerial.h"
#include "ManualState.h"
#include <Arduino.h>
#include "pinFile.h"
#include "GenericState.h"


ManualState::ManualState(
  Servo &servo,
  LiquidCrystal_I2C &lcdRef
)
: GenericState(servo, lcdRef) {
  first_poten_value = 0;
  new_poten_value = 0;
}

ManualState::~ManualState() {}

void ManualState::enterState() {
  clearLCD();
  // closeMotor();
  // first_poten_value = servoRead();  
  first_poten_value = analogRead(POTEN_PIN);                  // equivalent to old poten value
  new_poten_value = first_poten_value;
  Serial.println("esp32/state_change_update Entered_Manual_State");
  writeOnDisplay("Manual Mode", String(servoRead()).c_str());
}

GenericState *ManualState::update(String data_read) {
  static unsigned long last_mqtt_time = 0;
  const int LOCKOUT_DELAY = 1000;

  // if we have a message and it's a number just open it
  if (data_read != "" && isdigit(data_read.charAt(0))) {
    changeMotorOpenness(atoi(data_read.c_str()));
    last_mqtt_time = millis();
  }

  else {
    if (millis() - last_mqtt_time > LOCKOUT_DELAY) {
      new_poten_value = analogRead(POTEN_PIN);

      if (abs(new_poten_value - first_poten_value) >= 3) {
        // potentiometer used
        int value_to_write = map(new_poten_value, 0, 1023, 0, 90);
        Serial.print("VALUE IS => ");
        Serial.println(value_to_write);
        changeMotorOpenness(value_to_write);
        first_poten_value = new_poten_value;
      }
    }
  }
  return this;
}

void ManualState::exitState() {
  // Serial.println("Exited Automatic State");
}
