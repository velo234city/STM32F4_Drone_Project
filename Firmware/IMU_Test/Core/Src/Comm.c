#include "Comm.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Internal handle pointer
static UART_HandleTypeDef *_huart = NULL;

// RX single byte buffer for interrupt receive
static uint8_t  rx_byte;
static char     rx_line[COMM_RX_BUF_SIZE];
static uint8_t  rx_idx = 0;
static uint8_t  line_ready = 0;

// ─────────────────────────────────────────────────────────────
// Comm_Init
// Store UART handle and start byte-by-byte interrupt receive
// ─────────────────────────────────────────────────────────────
void Comm_Init(UART_HandleTypeDef *huart)
{
    _huart = huart;
    // Start listening for first byte
    HAL_UART_Receive_IT(_huart, &rx_byte, 1);
}

// ─────────────────────────────────────────────────────────────
// Comm_SendIMU
// Formats and sends one IMU packet over UART2 to ESP32-CAM
// Format: $IMU,ax,ay,az,gx,gy,gz,temp\r\n
// ─────────────────────────────────────────────────────────────
void Comm_SendIMU(float ax, float ay, float az,
                  float gx, float gy, float gz,
                  float temp)
{
    char tx_buf[COMM_TX_BUF_SIZE];

    int len = snprintf(tx_buf, sizeof(tx_buf),
        "$IMU,%.3f,%.3f,%.3f,%.2f,%.2f,%.2f,%.1f\r\n",
        ax, ay, az, gx, gy, gz, temp);

    HAL_UART_Transmit(_huart, (uint8_t*)tx_buf, len, HAL_MAX_DELAY);
}

// ─────────────────────────────────────────────────────────────
// HAL_UART_RxCpltCallback
// Called automatically when 1 byte is received via interrupt
// Builds a line in rx_line buffer, sets line_ready when \n seen
// ─────────────────────────────────────────────────────────────
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        if (rx_byte == '\n')
        {
            rx_line[rx_idx] = '\0'; // null terminate
            rx_idx    = 0;
            line_ready = 1;         // signal main loop
        }
        else if (rx_byte != '\r')   // ignore \r
        {
            if (rx_idx < COMM_RX_BUF_SIZE - 1)
                rx_line[rx_idx++] = rx_byte;
        }
        // Re-arm for next byte
        HAL_UART_Receive_IT(_huart, &rx_byte, 1);
    }
}

// ─────────────────────────────────────────────────────────────
// Comm_ReceiveCmd
// Call this in main loop — returns 1 if a command was parsed
// Format: $CMD,CALIB\r\n  or  $CMD,MODE,1\r\n
// ─────────────────────────────────────────────────────────────
uint8_t Comm_ReceiveCmd(Comm_Command *cmd)
{
    if (!line_ready) return 0;
    line_ready = 0;

    cmd->type  = CMD_NONE;
    cmd->value = 0;

    // Must start with $CMD
    if (strncmp(rx_line, "$CMD,", 5) != 0) return 0;

    char *token = rx_line + 5; // skip "$CMD,"

    if (strncmp(token, "CALIB", 5) == 0)
    {
        cmd->type = CMD_CALIB;
        return 1;
    }
    else if (strncmp(token, "PING", 4) == 0)
    {
        cmd->type = CMD_PING;
        return 1;
    }
    else if (strncmp(token, "MODE,", 5) == 0)
    {
        cmd->type  = CMD_MODE;
        cmd->value = atoi(token + 5);
        return 1;
    }

    return 0; // unknown command
}