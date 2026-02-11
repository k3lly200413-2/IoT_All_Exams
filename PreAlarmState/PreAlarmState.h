#ifndef PREAL_H
#define PREAL_H

#include "GenericState.h"

class PreAlarmState : public GenericState
{
private:
    int maxTemp2;
    int maxTemp1;
    unsigned int initalTime;
    unsigned int T4;
    GenericState* returnTicket;

public:
    PreAlarmState(
        int leds[3], 
        Servo &servo, 
        LiquidCrystal_I2C &lcd, 
        int pin_echo, 
        int pin_trig, 
        NewPing &sonarUsed,
        int pirPin,
        uint8_t analog_pin,
        float beta,
        GenericState* stateToReturnTo
    );
    ~PreAlarmState();

    void enterState() override;
    bool canEmergencyStop() const override; 
    GenericState* update() override;
    void exitState() override;
    GenericState* clone() override;
};

#endif