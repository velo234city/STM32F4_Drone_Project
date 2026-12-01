#include <Arduino.h>
#include "config.h"
#include "wifi_helper.h"
#include "mqtt.h"
#include "camera.h"
#include "uart.h"

void setup() {
 Serial.begin(115200);
  initCamera();
  delay(1000);

  connectWiFi();
  initMQTT();

  // initUART();

  Serial.println("System ready"); 
}

void loop() {



  
 // Maintain MQTT connection
  if (!mqttClient.connected()) {
    mqttReconnect();
  }
  mqttClient.loop(); 


  // Capture and process image every 30 seconds using the helper
  static unsigned long lastCapture = 0;
  if (millis() - lastCapture > 30000) {
    captureAndSendImage();   // this will print image size (and optionally send via MQTT)
    lastCapture = millis();
  }

   // Publish test telemetry every 10 seconds
  static unsigned long lastPub = 0;
  if (millis() - lastPub > 10000) {
    StaticJsonDocument<200> doc;
    doc["test"] = 123;
    char buffer[256];
    serializeJson(doc, buffer);
    mqttPublishTelemetry(buffer);
    lastPub = millis();
  } 

  /*// Handle UART commands from STM32
  String cmd;
  if (readFromSTM32(cmd)) {
    Serial.print("Command from STM32: ");
    Serial.println(cmd);
    if (cmd == "TAKE_PHOTO") {
      bool ok = captureAndSendImage();
      sendToSTM32(ok ? "PHOTO_OK" : "PHOTO_FAIL");
    }
    else if (cmd == "PING") {
      sendToSTM32("PONG");
    }
    // Add more commands as needed
  }

  // Optional: publish periodic telemetry (e.g., uptime, free heap)
  static unsigned long lastTelemetry = 0;
  if (millis() - lastTelemetry > 30000) { // every 30 seconds
    StaticJsonDocument<200> doc;
    doc["free_heap"] = ESP.getFreeHeap();
    doc["uptime"] = millis() / 1000;
    char buffer[256];
    serializeJson(doc, buffer);
    mqttPublishTelemetry(buffer);
    lastTelemetry = millis();
  }*/
}