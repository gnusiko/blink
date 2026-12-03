#include "storage.h"
#include <avr/eeprom.h>

// Создаём переменную в памяти eeprom
static Settings_t EEMEM ee_settings;

void Storage_Write(const Settings_t *data){
  if(data == 0)  return;

  eeprom_update_block((const void *)data, (void *)&ee_settings, sizeof(Settings_t));
}

void Storage_Read(Settings_t *data){
  if(data == 0)  return;

  // Читаем структуру из eeprom
  eeprom_read_block((void *)data, (const void *)&ee_settings, sizeof(Settings_t));

  // Проверяем структуру на наличие мусора
  if(data->key != STORAGE_KEY){
    data->key = STORAGE_KEY;
    data->led_state = 0;
    Storage_Write(data);
  } 
}
