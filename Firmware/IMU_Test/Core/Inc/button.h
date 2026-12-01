#ifndef BUTTON_H
#define BUTTON_H

#include "stm32f4xx_hal.h"

// Default debounce time in milliseconds
// Override by defining DEBOUNCE_MS before including this header
#ifndef DEBOUNCE_MS
#define DEBOUNCE_MS  50
#endif

// Button state
typedef enum {
    BUTTON_IDLE    = 0,
    BUTTON_PRESSED,
    BUTTON_HELD,
    BUTTON_RELEASED
} Button_State;

// Button configuration struct
// Allows any GPIO pin/port to be used — not hardcoded to one pin
typedef struct {
    GPIO_TypeDef *port;       // e.g. GPIOA
    uint16_t      pin;        // e.g. GPIO_PIN_0
    GPIO_PinState active_level; // GPIO_PIN_SET if active HIGH
                                // GPIO_PIN_RESET if active LOW
} Button_t;

// Function prototypes
void         Button_Init(Button_t *btn, GPIO_TypeDef *port,
                         uint16_t pin, GPIO_PinState active_level);
Button_State Button_GetState(Button_t *btn);
uint8_t      Button_WaitForPress(Button_t *btn);
uint8_t      Button_WaitForPressTimeout(Button_t *btn, uint32_t timeout_ms);
uint8_t      Button_IsHeld(Button_t *btn, uint32_t hold_ms);

#endif // BUTTON_H