#include "StateManager.h"
#include "GenericState.h"
#include <Arduino.h>


StateManager::StateManager(
  GenericState* startingState
)
{
  currentState = startingState;
  // generalState = NULL;
}

void StateManager::init()
{
  if (currentState != nullptr)
  {
    currentState->enterState();
  }
}

GenericState* StateManager::update(String data)
{
  return currentState->update(data);
  // Serial.println("Update");
}

void StateManager::setState(GenericState* newState)
{
  // 1. Exit the OLD state (only if it exists)
  if (currentState != nullptr)
  {
    currentState->exitState();
  }

  // 2. Update the pointer (Always do this!)
  currentState = newState;

  // 3. Enter the NEW state (only if it exists)
  if (currentState != nullptr) 
  {
    currentState->enterState();
  }
}
