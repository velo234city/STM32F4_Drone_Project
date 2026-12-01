#include "Button.h"

// -----------------------------------------------------------------
// Button_Init
// Configure a button struct with its GPIO port, pin, and
// whether it reads HIGH or LOW when pressed
// -----------------------------------------------------------------
void Button_Init(Button_t *btn, GPIO_TypeDef *port,
                 uint16_t pin, GPIO_PinState active_level)
{
    btn->port         = port;
    btn->pin          = pin;
    btn->active_level = active_level;
}

// -----------------------------------------------------------------
// Button_GetState
// Returns the current debounced state of the button
// Non-blocking — call repeatedly in a loop if needed
// -----------------------------------------------------------------
Button_State Button_GetState(Button_t *btn)
{
    static GPIO_PinState last_raw       = GPIO_PIN_RESET;
    static GPIO_PinState confirmed_state = GPIO_PIN_RESET;
    static uint32_t      stable_since   = 0;

    GPIO_PinState raw = HAL_GPIO_ReadPin(btn->port, btn->pin);

    if (raw != last_raw)
    {
        // State changed — start timing the new state
        stable_since = HAL_GetTick();
        last_raw     = raw;
    }
    else if ((HAL_GetTick() - stable_since) >= DEBOUNCE_MS)
    {
        // State has been stable long enough — confirm it
        if (raw != confirmed_state)
        {
            confirmed_state = raw;

            if (confirmed_state == btn->active_level)
                return BUTTON_PRESSED;
            else
                return BUTTON_RELEASED;
        }
    }

    // No change confirmed yet
    if (confirmed_state == btn->active_level)
        return BUTTON_HELD;

    return BUTTON_IDLE;
}

// -----------------------------------------------------------------
// Button_WaitForPress
// Blocking — waits indefinitely until a clean press and release
// is confirmed. Returns 1 when done.
// -----------------------------------------------------------------
uint8_t Button_WaitForPress(Button_t *btn)
{
    uint32_t      stable_start = 0;
    GPIO_PinState last_state   = (btn->active_level == GPIO_PIN_SET)
                                  ? GPIO_PIN_RESET
                                  : GPIO_PIN_SET;
    GPIO_PinState current;

    // Wait for confirmed press
    while(1)
    {
        current = HAL_GPIO_ReadPin(btn->port, btn->pin);

        if (current == btn->active_level &&
            last_state != btn->active_level)
        {
            // Transition into active state — start timer
            stable_start = HAL_GetTick();
        }
        else if (current == btn->active_level &&
                 last_state == btn->active_level)
        {
            // Still in active state — check duration
            if ((HAL_GetTick() - stable_start) >= DEBOUNCE_MS)
            {
                // Confirmed press — now wait for clean release
                while(HAL_GPIO_ReadPin(btn->port, btn->pin)
                      == btn->active_level);
                HAL_Delay(DEBOUNCE_MS); // debounce the release
                return 1;
            }
        }
        else
        {
            // Bounced back — reset timer
            stable_start = 0;
        }

        last_state = current;
        HAL_Delay(5); // poll every 5ms
    }
}

// -----------------------------------------------------------------
// Button_WaitForPressTimeout
// Same as WaitForPress but gives up after timeout_ms milliseconds
// Returns 1 if pressed, 0 if timed out
// Useful for optional calibration skipping
// -----------------------------------------------------------------
uint8_t Button_WaitForPressTimeout(Button_t *btn, uint32_t timeout_ms)
{
    uint32_t      deadline     = HAL_GetTick() + timeout_ms;
    uint32_t      stable_start = 0;
    GPIO_PinState last_state   = (btn->active_level == GPIO_PIN_SET)
                                  ? GPIO_PIN_RESET
                                  : GPIO_PIN_SET;
    GPIO_PinState current;

    while(HAL_GetTick() < deadline)
    {
        current = HAL_GPIO_ReadPin(btn->port, btn->pin);

        if (current == btn->active_level &&
            last_state != btn->active_level)
        {
            stable_start = HAL_GetTick();
        }
        else if (current == btn->active_level &&
                 last_state == btn->active_level)
        {
            if ((HAL_GetTick() - stable_start) >= DEBOUNCE_MS)
            {
                while(HAL_GPIO_ReadPin(btn->port, btn->pin)
                      == btn->active_level);
                HAL_Delay(DEBOUNCE_MS);
                return 1; // pressed in time
            }
        }
        else
        {
            stable_start = 0;
        }

        last_state = current;
        HAL_Delay(5);
    }

    return 0; // timed out
}

// -----------------------------------------------------------------
// Button_IsHeld
// Returns 1 if button is held continuously for hold_ms duration
// Useful for long-press detection (e.g. enter config mode)
// -----------------------------------------------------------------
uint8_t Button_IsHeld(Button_t *btn, uint32_t hold_ms)
{
    if (HAL_GPIO_ReadPin(btn->port, btn->pin) != btn->active_level)
        return 0; // not even pressed

    uint32_t press_start = HAL_GetTick();

    while(HAL_GPIO_ReadPin(btn->port, btn->pin) == btn->active_level)
    {
        if ((HAL_GetTick() - press_start) >= hold_ms)
            return 1; // held long enough
        HAL_Delay(5);
    }

    return 0; // released before hold_ms
}