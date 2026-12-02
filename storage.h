#ifndef STORAGE_H
#define STORAGE_H

#include <stdint.h>

// Лежат ли наши данные в eeprom 
#define STORAGE_KEY  0x55

// Структура для eeprom
typedef struct{
  uint8_t key;
  uint8_t led_state;
}Settings_t;

void Storage_Write(const Settings_t *data);
void Storage_Read(Settings_t *data);

#endif
