#ifndef STATE_MANAGER_H
#define STATE_MANAGER_H

#include "GenericState.h"

class StateManager
{
  private:
    GenericState* currentState;

  public:
    StateManager(
      GenericState* startingState
    );
    
    virtual void init();

    virtual GenericState* update(String data);

    virtual void setState(GenericState* newState);
};

#endif
