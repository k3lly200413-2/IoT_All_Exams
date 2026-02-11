#include "WString.h"
#include "GenericConnectionState.h"
#include "ConnectedState.h"
#include <PubSubClient.h>
#include "pinFile.h"
#include <Arduino.h>

ConnectedState::ConnectedState(PubSubClient* mqtt_client, String clientId, const char* topic)
{
  // Serial.println("CONNECTED");
  this->mqtt_client = mqtt_client;
  this->clientId = clientId;
  this->topic = topic;
}


ConnectedState::~ConnectedState()
{
  // Serial.println("Initialized Connected State");
}

void ConnectedState::enterState() 
{
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
}

bool ConnectedState::update() 
{
  // if we're not connected return false
  if (!mqtt_client->connected())
  {
    return false;
  }

  // get the data that has been set before
  int data = getWaterData();

  // Since we already checked that the value is > -1 we can publish without checking 
  // Publish the data
  String msg = String(data);
  // Serial.println("PUBLISH");
  mqtt_client->publish(this->topic, msg.c_str());
  return true;
}
