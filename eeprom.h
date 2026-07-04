//eeprom.h
#ifndef EEPROM_H
#define EEPROM_H
#include <linux/types.h>
#include<linux/fs.h>

#define EEPROM_SIZE 100
ssize_t eeprom_read(char *eeprom, char __user *user_buffer , size_t len , loff_t *off);
ssize_t eeprom_write(char *eeprom, const char __user *buff , size_t len , loff_t *off);
void eeprom_clear(char *eeprom);
#endif