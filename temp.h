//temp.h

#ifndef TEMP_H
#define TEMP_H
#include <linux/types.h>
int get_temp(int *temp , int __user *user_temp);
int set_temp(int *temp , int __user *user_temp);
#endif