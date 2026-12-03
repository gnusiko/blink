#define F_CPU 8000000UL
#include "led.h"
#include <util/delay.h>
#include <avr/wdt.h>

LedError_t Led_Init(Led_t *led, GpioPin_t hw_pin){
  if(led == 0 || hw_pin.ddr == 0 || hw_pin.port == 0 || hw_pin.pin == 0){
    return LED_ERR_NULL_PTR;
  }
  if(hw_pin.bit > 7){
    return LED_ERR_BAD_PIN;
  }
  led->hw = hw_pin;

  *(led->hw.ddr) |= (1 << led->hw.bit);
  *(led->hw.port) &= ~(1 << led->hw.bit);

  return LED_OK;
}

void Led_On(Led_t *led){
  if(led == 0)  return;
  *(led->hw.port) |= (1 << led->hw.bit);
}

void Led_Off(Led_t *led){
  if(led == 0)  return;
  *(led->hw.port) &= ~(1 << led->hw.bit);
}

void Led_WriteState(Led_t *led, uint8_t state){
  if(state)  Led_On(led);
  else       Led_Off(led);
}

uint8_t Led_ReadState(const Led_t *led){
  if(led == 0)  return 0;
  return (*(led->hw.port) & (1 << led->hw.bit)) ? 1 : 0;
}

uint8_t Led_IsWireOk(const Led_t *led){
  if(led == 0) return 0;
  uint8_t expected = (*(led->hw.port) & (1 << led->hw.bit)) ? 1 : 0;
  uint8_t actual   = (*(led->hw.pin)  & (1 << led->hw.bit)) ? 1 : 0;
  return (expected == actual);
}

void Led_Toggle(Led_t *led){
  if(Led_ReadState(led))  Led_Off(led);
  else                    Led_On(led);
}

void Led_BlinkPattern(Led_t *led, uint8_t count){
  if(led == 0)  return;

  Led_Off(led);
  _delay_ms(300);

  for(uint8_t i = 0; i < count; i++){
    Led_On(led);
    _delay_ms(150);
    Led_Off(led);
    _delay_ms(150);
    wdt_reset();
  }
  _delay_ms(500);
}