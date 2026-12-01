#ifndef COMM_H
#define COMM_H

#include "stm32f4xx_hal.h"
#include "usart.h"

// Packet header and terminator
#define COMM_HEADER     "$IMU"
#define COMM_TERMINATOR "\r\n"

// Max packet length
#define COMM_TX_BUF_SIZE  128
#define COMM_RX_BUF_SIZE  64

// Incoming command tokens
#define CMD_HEADER        "$CMD"

// Command types
typedef enum {
    CMD_NONE    = 0,
    CMD_CALIB,        // recalibrate IMU
    CMD_MODE,         // change processing mode
    CMD_PING          // connectivity check
} Comm_CmdType;

// Parsed command struct
typedef struct {
    Comm_CmdType type;
    int32_t      value;  // optional numeric parameter
} Comm_Command;

// Function prototypes
void Comm_Init(UART_HandleTypeDef *huart);
void Comm_SendIMU(float ax, float ay, float az,
                  float gx, float gy, float gz,
                  float temp);
uint8_t Comm_ReceiveCmd(Comm_Command *cmd);

#endif // COMM_H