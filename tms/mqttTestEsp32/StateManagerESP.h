#ifndef MANAGERESP
#define MANAGERESP

# include <Arduino.h>
#include "GenericConnectionState.h"

class StateManagerESP
{
private:
    GenericConnectionState* currentState;
    GenericConnectionState* previousState;
public:
    StateManagerESP();
    ~StateManagerESP();
    void enterState(GenericConnectionState* currentState);
    bool update();
    void exitState();
    void setState(GenericConnectionState* newState);
    void setData(int data);
};

#endif
