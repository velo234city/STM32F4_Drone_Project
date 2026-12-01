#include <stdio.h>
#include "usart.h"

/* Only fputc needed when MicroLIB is enabled */
/* MicroLIB handles everything else internally */

int fputc(int ch, FILE *f)
{
    extern UART_HandleTypeDef huart1;
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}