#ifndef FULLALARM_H
#define FULLALARM_H

#include "GenericState.h"

class FullAlarmState : public GenericState
{
private:
    GenericState* previousState;
public:
    FullAlarmState(
        int leds[3], 
        Servo &servo, 
        LiquidCrystal_I2C &lcd, 
        int pin_echo, 
        int pin_trig, 
        NewPing &sonarUsed,
        int pirPin,
        uint8_t analog_pin,
        float beta,
        GenericState* previousState
    );
    ~FullAlarmState();

    void enterState() override;
    bool canEmergencyStop() const override; 
    GenericState* update() override;
    GenericState* getPreviousState();
    void exitState() override;
    GenericState* clone() override;
};

#endif