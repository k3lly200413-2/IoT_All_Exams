#ifndef MANAGERSONAR
#define MANAGERSONAR

# include <Arduino.h>
#include "GenericWaterState.h"

class StateManagerSonar
{
private:
    GenericWaterState* currentState;
    GenericWaterState* previousState;
public:
    StateManagerSonar();
    ~StateManagerSonar();
    void enterState(GenericWaterState* currentState);
    void update();
    void exitState();
    void setState(GenericWaterState* nextState);
};

#endif
