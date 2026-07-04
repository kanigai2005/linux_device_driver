//led.c

#include <linux/kernel.h>
#include <linux/types.h>
#include <linux/printk.h>

#include "led.h"
void led_init(bool *led)
{
    *led = false;
    printk(KERN_INFO "LED initialized to OFF state\n");
}

void led_on(bool *led)
{
    *led = true;
    printk(KERN_INFO "LED turned ON\n");
}

void led_off(bool *led)
{
    *led = false;
    printk(KERN_INFO "LED turned OFF\n");
}

bool led_get(bool *led)
{
    return *led;
}
