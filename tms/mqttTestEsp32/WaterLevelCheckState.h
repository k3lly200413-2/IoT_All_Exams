#ifndef WATER
#define WATER
#include "GenericWaterState.h"
#include <Arduino.h>


class WaterLevelCheck : public GenericWaterState
{
private:
    unsigned long data;
    float raw_dist;
    float final_dist;

public:
    WaterLevelCheck(/* args */);
    ~WaterLevelCheck();
    void enterState();
    int update() override;
};

#endif