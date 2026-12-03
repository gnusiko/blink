#ifndef LED_H
#define LED_H

#include <stdint.h>
#include "gpio.h"

typedef enum{
    LED_OK = 0,
    LED_ERR_NULL_PTR,
    LED_ERR_BAD_PIN
}LedError_t;

typedef struct {
    GpioPin_t hw;
}Led_t;


LedError_t Led_Init(Led_t *led, GpioPin_t hw_pin);
void Led_On(Led_t *led);
void Led_Off(Led_t *led);

void Led_WriteState(Led_t *led, uint8_t state);
uint8_t Led_ReadState(const Led_t *led);
uint8_t Led_IsWireOk(const Led_t *led);  // Проверка уровня сигнала

void Led_Toggle(Led_t *led);
void Led_BlinkPattern(Led_t *led, uint8_t count);

#endif
