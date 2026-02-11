#include "GenericConnectionState.h"
#include <Arduino.h>

GenericConnectionState::GenericConnectionState(/* args */)
{
    
}

GenericConnectionState::~GenericConnectionState()
{

}

bool GenericConnectionState::update()
{}

void GenericConnectionState::setWaterData(int waterData)
{
    this->waterData = waterData;
}

int GenericConnectionState::getWaterData()
{
    return this->waterData;
}

void GenericConnectionState::enterState()
{

}
