#ifndef LED_H
#define LED_H

#include <stdint.h>

void Led_Init(void);
void Led_On(void);
void Led_Off(void);

void Led_WriteState(uint8_t state);
uint8_t Led_ReadState(void);
uint8_t Led_IsHardwareOk(void);  // Проверка уровня сигнала

void LedToggle(void);

#endif
