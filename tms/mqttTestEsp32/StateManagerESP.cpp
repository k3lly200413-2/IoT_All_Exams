#include <PubSubClient.h>

#include "StateManagerESP.h"
#include "GenericConnectionState.h"
#include <Arduino.h>

StateManagerESP::StateManagerESP()
{
  currentState = nullptr;
  previousState = nullptr;
}

StateManagerESP::~StateManagerESP()
{
  // delete currentState;
  // delete previousState;
}

void StateManagerESP::enterState(GenericConnectionState* currentState)
{
  this->currentState = currentState;
  this->previousState = currentState;
}

bool StateManagerESP::update()  
{
  // Serial.println("Printing");
  if (currentState != nullptr)
  {
    return currentState->update();
  }
  return false;
}

void StateManagerESP::exitState()
{

}

void StateManagerESP::setState(GenericConnectionState* newState)
{
  if (currentState != nullptr)
  {
    currentState->exitState();
  }
  previousState = currentState;
  currentState = newState;
  if (currentState != nullptr)
  {
    currentState->enterState();
  }
}

void StateManagerESP::setData(int data)
{
  currentState->setWaterData(data);
}