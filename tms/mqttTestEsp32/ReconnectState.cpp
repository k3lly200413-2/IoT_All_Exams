#include "esp32-hal-gpio.h"
#include "ReconnectState.h"
#include "GenericConnectionState.h"
#include <Arduino.h>
#include <PubSubClient.h>
#include "pinFile.h"

 
ReconnectState::ReconnectState(PubSubClient* mqttClient, const char* mqtt_username, const char* mqtt_password)
{
    this->mqtt_username = mqtt_username;
    this->mqtt_password = mqtt_password;
    this->clientId = "";
    this->mqttClient = mqttClient;
}

void ReconnectState::enterState() 
{
    // Serial.println("ENTERED RECON STATE");
    // Serial.println("Connecting to MQTT...");
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
}

bool ReconnectState::update() 
{
    // if the id is not set
    if (this->clientId == "")
    {   
        // Create a random string
        this->clientId = "ESP32-" + String(randomSeed(micros()), HEX);
    }
    // if we connect set the green led and return true
    if (
            mqttClient->connect
            (
                clientId.c_str(),
                this->mqtt_username,
                this->mqtt_password
            )
        ) 
    {
        digitalWrite(RED_LED, LOW);
        digitalWrite(GREEN_LED, HIGH);

        // Serial.println("Connected");
        return true;
    }
    else
    {
        // if we can't connect log the error
        Serial.print("Failed rc= ");

        Serial.println(mqttClient->state());
        // Serial.println(" retrying in 1s");
        return false;
    }
}

ReconnectState::~ReconnectState()
{
    // Serial.println("Hopefully connected because we aint trying no more");
}