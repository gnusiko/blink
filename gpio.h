#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

typedef struct{
  uint8_t *ddr;
  uint8_t *port;
  uint8_t *pin;
  uint8_t bit;
}GpioPin_t;

#endif
