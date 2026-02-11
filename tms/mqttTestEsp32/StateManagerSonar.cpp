#include <PubSubClient.h>

#include "StateManagerSonar.h"
#include "GenericWaterState.h"
#include <Arduino.h>

StateManagerSonar::StateManagerSonar()
{
  currentState = nullptr;
  previousState = nullptr;
}

StateManagerSonar::~StateManagerSonar()
{
}

void StateManagerSonar::enterState(GenericWaterState* currentState)
{
  this->currentState = currentState;
  this->previousState = currentState;
}

void StateManagerSonar::update()
{
  if (currentState != nullptr)
  {
    currentState->update();
  }
}

void StateManagerSonar::exitState()
{

}

void StateManagerSonar::setState(GenericWaterState* newState)
{
  if (currentState != nullptr)
  {
    currentState->exitState();
    previousState = currentState;
    currentState = newState;
    currentState->enterState();
  }
}
