#include "WaterLevelCheckState.h"
#include "Arduino.h"
// #include <NewPing.h>

#define TRIG_PIN 41
#define ECHO_PIN 40
#define MAX_DISTANCE 200

#define ERROR_COMPENSATION 1.03

WaterLevelCheck::WaterLevelCheck()
{}

void WaterLevelCheck::enterState() 
{
    // this->data = data;
}

int WaterLevelCheck::update() 
{
    // For sonar 
    digitalWrite(TRIG_PIN, LOW);    // Ensure pin is low
    delayMicroseconds(2);           // Wait for stability in case
    digitalWrite(TRIG_PIN, HIGH);   // Turn on trigger pin
    delayMicroseconds(10);          // Keep on for 10 microseconds ( needed by sensor )
    digitalWrite(TRIG_PIN, LOW);    // Turn off

    long duration = pulseIn(ECHO_PIN, HIGH, 30000); // waits for the pin to go low, if it doesn't happen withing 30 ms stop

    if (duration > 0) {

        this->raw_dist = (duration * 0.0343) / 2;
        this->final_dist = raw_dist * ERROR_COMPENSATION;

        // String msg = String(final_dist); 
        /*
        c_str returns a const char* that points to a null-terminated string (i.e., a C-style string).
        It is useful when you want to pass the "contents" of an std::string to a function that expects to work with a C-style string.
        */
    }
    else 
    {
        return -1;
    }

    return this->final_dist; 
}

WaterLevelCheck::~WaterLevelCheck()
{

}


