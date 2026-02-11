#ifndef CONNECTED
#define CONNECTED
#include "GenericConnectionState.h"
#include <Arduino.h>
#include <PubSubClient.h>

class ConnectedState : public GenericConnectionState
{
private:
    PubSubClient* mqtt_client;
    String clientId;
    const char* topic;
    unsigned long data;
public:
    ConnectedState(
        PubSubClient* mqtt_client, String clientId, const char* topic);    
    ~ConnectedState();
    bool update() override;
    void enterState() override;
};

#endif
