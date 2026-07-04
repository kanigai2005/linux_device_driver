//temp.c

#include <linux/types.h>
#include <linux/uaccess.h>

#include "temp.h"

int get_temp(int *temp , int __user *user_temp)
{
    if (copy_to_user(user_temp, temp, sizeof(*temp)))
    {
        pr_err("Failed to copy temperature to user\n");
        return -EFAULT;
    }
    pr_info("Temperature value sent to user : %d\n", *temp);
    return 0;
}

int set_temp(int *temp , int __user *user_temp)
{
    if (copy_from_user(temp, user_temp, sizeof(*temp)))
    {
        pr_err("Failed to copy temperature from user\n");
        return -EFAULT;
    }
    pr_info("Temperature value received from user : %d\n", *temp);
    return 0;
}