#include <Arduino.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include "GenericWaterState.h"
#include "GenericConnectionState.h"
#include "StateManagerESP.h"
#include "StateManagerSonar.h"
#include <WiFi.h>
#include "ConnectedState.h"
#include "WaterLevelCheckState.h"
#include "ReconnectState.h"
#include "pinFile.h"

TaskHandle_t connectionUpdate;
TaskHandle_t waterUpdate;

// Pins
#define TRIG_PIN 41
#define ECHO_PIN 40
// Error correction because sensor uses 5V in but my ESP32 only outputs 3.3 so I need to correct the calculation 
#define ERROR_COMPENSATION 1.03

// Wi-Fi
const char* ssid = "CesenaNet";
const char* password = "A1405690104j";

// MQTT
// Link to the cluster taken from the site
  const char* mqtt_broker = "7d5d1b5d71624111bc4ab062aed42ba9.s1.eu.hivemq.cloud";
  const int mqtt_port = 8883;
// Credentials for specific user 
  const char* mqtt_username = "kelly";
  const char* mqtt_password = "TestTest1";
// Topic for this specific device
  const char* topic_publish_ir = "esp32/sonar_sensor";

bool wasConnected;

int waterData;

// connect without certifications
  WiFiClientSecure wifiClient;
// Library to Subscribe and publish
  PubSubClient mqttClient(wifiClient);

// Static object decleration to help with memory 
StateManagerSonar* stateManagerSonar = new StateManagerSonar();
StateManagerESP* stateManagerESP = new StateManagerESP();

String clientId = "";

GenericConnectionState* connectedState = NULL;

GenericConnectionState* reconnectState = NULL;

GenericWaterState* waterLevelCheck = new WaterLevelCheck();

// TODO: Add certs for WiFi

void setupMQTT() {
  mqttClient.setServer(mqtt_broker, mqtt_port);
  // Increase buffer just in case
  mqttClient.setBufferSize(512);
}

void setup() {
  Serial.begin(115200);

  // Create unique client ID
  clientId = "ESP32-" + String(random(0xffff), HEX);

  // Assing objects
  reconnectState = new ReconnectState(
    &mqttClient,
    mqtt_username,
    mqtt_password
  );

  connectedState = new ConnectedState(
    &mqttClient, 
    clientId, 
    topic_publish_ir
  );

  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  // 2. WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    // Display that not yet connected
    delay(500);
    Serial.print(".");
  }
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  Serial.println("\nWiFi Connected");

  // 3. Secure Client & MQTT
  wifiClient.setInsecure();
  setupMQTT();

  stateManagerESP->enterState(reconnectState);

  stateManagerSonar->enterState(waterLevelCheck);

  wasConnected = false;

  xTaskCreatePinnedToCore(connectionUpdateCode, "connectionUpdate", 10000, NULL, 1, &connectionUpdate, 0);
  delay(500);
  
  xTaskCreatePinnedToCore(waterUpdateCode, "waterUpdate", 10000, NULL, 1, &waterUpdate, 1);
  delay(500);

}

void loop() {
  
}

void connectionUpdateCode(void* parameter)
{
  for (;;)
  {
    bool stateUpdate = stateManagerESP->update();
    Serial.print("State => ");
    Serial.println(stateUpdate);
    Serial.print("Connected => ");
    Serial.println(wasConnected);
    // if update failed and it was previously connected
    if (!stateUpdate && wasConnected)
    {
      // Serial.println("UPDATE WAS FALSE");
      stateManagerESP->setState(reconnectState);
      wasConnected = false;
    }
    // if the update is true and it wasn't connected previously
    else if (stateUpdate && !wasConnected)
    {
      // Serial.println("UPDATE WAS TRUE");
      stateManagerESP->setState(connectedState);
      wasConnected = true;
    }
    delay(500);
  }
}

void waterUpdateCode(void* parameter)
{
  for (;;)
  {
    // all that is needed is to run the update
    waterData = stateManagerSonar->update();
    // Serial.println(waterData);
    // if there is no problem set the data
    if (waterData > -1)
    {
      stateManagerESP->setData(waterData);
      // stateManagerESP->update();
    }
    delay(500);
  }
}
