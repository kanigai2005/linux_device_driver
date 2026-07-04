//led.h

#ifndef LED_H
#define LED_H
#include<linux/types.h>

void led_init(bool *led);
void led_on(bool *led);
void led_off(bool *led);
bool led_get(bool *led);

#endif