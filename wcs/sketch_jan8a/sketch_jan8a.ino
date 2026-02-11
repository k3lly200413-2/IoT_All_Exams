#include <Arduino.h>
#include "pinFile.h"
#include "GenericState.h"
#include "StateManager.h"
#include "AutomaticState.h"
#include "ManualState.h"
#include "NOT_AVAILABLE.h"

Servo myServo;
LiquidCrystal_I2C lcd(I2C_ADDRESS, 16, 2);

AutomaticState* automaticState = nullptr;
ManualState* manualState = nullptr;
NotAvailableState* notAvailableState = nullptr;

GenericState* currentState = nullptr;
StateManager* stateManager = nullptr;

bool autoState;

int lastButtonState = LOW;

void setup() {
  Serial.begin(9600);
  Serial.println("------- BOOTING");
  lcd.init();
  lcd.backlight();

  myServo.attach(SERVO_PIN);

  pinMode(BUTTON_PIN, INPUT);
  // val = analogRead(potpin);            // reads the value of the potentiometer (value between 0 and 1023)
  // val = map(val, 0, 1023, 0, 180);

  automaticState = new AutomaticState(myServo, lcd);
  manualState = new ManualState(myServo, lcd);
  notAvailableState = new NotAvailableState(myServo, lcd);

  currentState = automaticState;
  stateManager = new StateManager(currentState);
  stateManager->init();
  
  // Serial.println("System Initialized");

  autoState = true;

  // myServo.write(90);
}

void loop() {

  int currentButtonState = digitalRead(BUTTON_PIN);
  String data = currentState->recvOneChar();

  // If we received something do something
  if (data != "") {
    if (data == "D") {
      notAvailableState->setPreviousState(currentState);
       
      // Switch to Error State
      currentState = notAvailableState;
      stateManager->setState(currentState);

    } else if (data == "A") {
      currentState = automaticState;
      autoState = true;
      stateManager->setState(currentState);

    } else if (data == "M") {
      currentState = manualState;
      autoState = false;
      stateManager->setState(currentState);
    }
  }

  else if (currentState != notAvailableState && currentButtonState == HIGH && lastButtonState == LOW) {
    if (autoState) {
      currentState = manualState;
    } else {
      currentState = automaticState;
    }
    stateManager->setState(currentState);
    autoState = !autoState;
  }

  currentState = stateManager->update(data);
  lastButtonState = currentButtonState;
}
