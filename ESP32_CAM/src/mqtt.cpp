#include <WiFi.h>
#include <PubSubClient.h>
#include "mqtt.h"
#include "config.h"

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

void initMQTT() {
  mqttClient.setServer(TB_SERVER, TB_PORT);
}

void mqttReconnect() {
  while (!mqttClient.connected()) {
    Serial.print("Connecting to ThingsBoard...");
    if (mqttClient.connect("ESP32CAM_Client", TB_TOKEN, NULL)) {
      Serial.println("connected!");
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" retry in 5s");
      delay(5000);
    }
  }
}

void mqttPublishTelemetry(const char* jsonPayload) {
  if (mqttClient.publish("v1/devices/me/telemetry", jsonPayload)) {
    Serial.println("Telemetry published");
  } else {
    Serial.println("Publish failed");
  }
}