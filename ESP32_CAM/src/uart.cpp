#include <Arduino.h>
#include "uart.h"
#include "config.h"

void initUART() {
  Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);
  Serial.println("UART initialized");
}

void sendToSTM32(const char* message) {
  Serial1.println(message);
}

bool readFromSTM32(String& command) {
  if (Serial1.available()) {
    command = Serial1.readStringUntil('\n');
    command.trim();
    return true;
  }
  return false;
}