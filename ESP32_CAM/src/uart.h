#ifndef UART_HELPER_H
#define UART_HELPER_H

#include <Arduino.h> 

void initUART();
void sendToSTM32(const char* message);
bool readFromSTM32(String& command);

#endif