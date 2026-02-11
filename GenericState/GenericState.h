#ifndef STATE_H
#define STATE_H
#include<Arduino.h>
#include<LiquidCrystal_I2C.h>
#include<Servo.h>
#include<NewPing.h>
#include "DHT11.h"

class GenericState
{
    protected:
        static bool alarmState;       
        int ledPins[3];
        LiquidCrystal_I2C &lcd;
        Servo &servoUsed;
        int trig_pin;
        int echo_pin;
        NewPing &sonar;
        int pirPin;
        int pirState;
        uint8_t analog_pin;
        float beta;
        float maxTemp;
        int initalTime;
        unsigned int T3;
        DHT11 sensorReader;

        void writeOnDisplay(int cursorX, int cursorY, char *text);
        
        void openMotor();
        // {
        //     servoUsed.write(180);
        // }
        
        void closeMotor();
        // {
        //     servoUsed.write(0);
        // }
        
        void changeLed(int ledIndex);
        // {
        //     digitalWrite(ledPins[ledIndex], newLedState);
        // }
        
        void turnOnAllLeds();
        // {
        //     for (int i = 0; i < 3; i++)
        //     {
        //         digitalWrite(ledPins[i], HIGH);
        //     }
        // }

        void turnOffAllLeds();
        // {
        //     for (int i = 0; i < 3; i++)
        //     {
        //         digitalWrite(ledPins[i], LOW);
        //     }
        // }

        bool preAlarmStateCheck();

        void setAlarmState(bool newState);

        void clearScreen();

        const char readChar();

    public:
        GenericState(
            int leds[3],
            Servo &servo,
            LiquidCrystal_I2C &lcdRef,
            int pin_echo,
            int pin_trig,
            NewPing &sonarUsed,
            int pirState,
            uint8_t analog_pin,
            float beta
        );
        // : servoUsed(servo), lcd(lcdRef) // Initializer list is required for References
        // {
        //     for(int i=0; i<3; i++) {
        //         ledPins[i] = leds[i];
        //     }
        // }

        // Destructor
        // Used when the class is no longer used
        virtual ~GenericState() {}
        
        virtual void enterState() = 0;

        virtual bool canEmergencyStop() const;
        
        virtual bool getAlarmState();

        virtual GenericState* update() = 0;
        
        virtual void exitState() = 0;

        virtual GenericState* clone() = 0;

        unsigned long getDistance();

        int getTemp();
        
};

#endif
