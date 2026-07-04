// eeprom.c

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/printk.h>
#include <linux/uaccess.h>
#include "eeprom.h"

ssize_t eeprom_read(char *eeprom, char __user *user_buffer, size_t len, loff_t *off)
{
    int not_copied, delta, to_copy = (len + *off) < EEPROM_SIZE ? len : (EEPROM_SIZE - *off);
    if (*off >= EEPROM_SIZE)
    {
        return 0;
    }
    not_copied = copy_to_user(user_buffer, &eeprom[*off], to_copy);
    delta = to_copy - not_copied;
    if (not_copied)
    {
        pr_warn("Failed to copy %d bytes to user\n", not_copied);
    }
    *off += delta;
    return delta;
}

ssize_t eeprom_write(char *eeprom, const char __user *buff, size_t len, loff_t *off)
{
    memset(eeprom, 0, EEPROM_SIZE);
    int not_copied, delta, to_copy = (len + *off) < EEPROM_SIZE ? len : (EEPROM_SIZE - *off);
    if (*off >= EEPROM_SIZE)
    {
        return 0;
    }
    not_copied = copy_from_user(&eeprom[*off], buff, to_copy);
    delta = to_copy - not_copied;
    if (not_copied)
    {
        pr_warn("Failed to copy %d bytes from user\n", not_copied);
    }
    *off += delta;
    return delta;
}

void eeprom_clear(char *eeprom)
{
    memset(eeprom, 0, EEPROM_SIZE);
    printk(KERN_INFO "EEPROM cleared successfully\n");
}