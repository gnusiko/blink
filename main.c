#define F_CPU 8000000UL
#include <avr/io.h>
#include <avr/wdt.h>
#include <util/delay.h>
#include "led.h"
#include "storage.h"
#include "sysinfo.h"

int main(void){
  ResetReason_t reset_reason = Sysinfo_GetResetReason();
  wdt_enable(WDTO_2S);

  Settings_t settings;
  Led_t first_led;
  GpioPin_t led_pin = {&DDRD, &PORTD, &PIND, PD0};

  if(Led_Init(&first_led, led_pin) != LED_OK)
    while(1);  // Будет перезагрузка wdt

  if(reset_reason == RESET_WATCHDOG){
    Led_BlinkPattern(&first_led, 5);
  }
  else if(reset_reason == RESET_BROWN_OUT){
    Led_BlinkPattern(&first_led, 3);
  }

  Storage_Read(&settings);
  Led_WriteState(&first_led, settings.led_state);

  while(1){
    _delay_ms(1000);
    Led_Toggle(&first_led);
    if(Led_IsWireOk(&first_led)){
      wdt_reset();
      settings.led_state = Led_ReadState(&first_led);
      Storage_Write(&settings);
    }
  }
}
