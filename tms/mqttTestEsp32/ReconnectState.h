#ifndef RECON
#define RECON
#include "GenericConnectionState.h"
#include <Arduino.h>
#include <PubSubClient.h>

class ReconnectState : public GenericConnectionState
{
private:
    PubSubClient* mqttClient;
    const char* mqtt_username;
    const char* mqtt_password;
    String clientId;
public:
    ReconnectState(PubSubClient* mqttClient, const char* mqtt_username, const char* mqtt_password);
    void enterState() override;
    ~ReconnectState();
    bool update() override;
};


#endif