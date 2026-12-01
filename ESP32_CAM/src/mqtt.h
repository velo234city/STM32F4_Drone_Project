#ifndef MQTT_H
#define MQTT_H

#include <PubSubClient.h>

extern PubSubClient mqttClient;

void initMQTT();
void mqttReconnect();
void mqttPublishTelemetry(const char* jsonPayload);

#endif