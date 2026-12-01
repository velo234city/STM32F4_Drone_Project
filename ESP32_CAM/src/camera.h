#ifndef CAMERA_HELPER_H
#define CAMERA_HELPER_H

#include <ArduinoJson.h>

bool initCamera();
bool captureAndSendImage();  // returns true if capture & send succeeded
void sendImageViaMQTT(uint8_t* fb, size_t len); // optional, you can implement

#endif