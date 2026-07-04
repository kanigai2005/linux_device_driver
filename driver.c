// driver.c
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/types.h>
#include <linux/platform_device.h>
#include <linux/cdev.h>
#include <linux/fs.h>
#include "ioctl.h"
#include "led.h"
#include "eeprom.h"
#include "temp.h"
static dev_t dev_nr;
static struct cdev my_cdev;
static struct class *my_class;

static struct my_device
{
    char eeprom[100];
    bool led;
    int temp;
} my_device;

static int my_open(struct inode *inode, struct file *filp)
{
    pr_info("my_dev - Major :%d ,Minor :%d\n", imajor(inode), iminor(inode));
    pr_info("filp position :%lld\n", filp->f_pos);
    pr_info("file mode :0x%x\n", filp->f_mode);
    pr_info("file flags :0x%x\n", filp->f_flags);
    return 0;
}

static int my_release(struct inode *inode, struct file *filp)
{
    pr_info("my_dev - file is closed\n");
    return 0;
}

static ssize_t my_read(struct file *filp, char __user *user_buffer, size_t len, loff_t *off)
{
    return eeprom_read(my_device.eeprom, user_buffer, len, off);
}

static ssize_t my_write(struct file *filp, const char __user *buff, size_t len, loff_t *off)
{
    return eeprom_write(my_device.eeprom, buff, len, off);
}

static long int my_ioctl(struct file *f, unsigned int cmd, unsigned long args)
{
    pr_info("my ioctl - cmd=0x%x args=0x%lx\n", cmd, args);
    switch (cmd)
    {
    case ON:
        led_on(&my_device.led);
        break;
    case OFF:
        led_off(&my_device.led);
        break;
    case GET_TEMP:
        return get_temp(&my_device.temp, (int __user *)args);
        break;
    case SET_TEMP:
        return set_temp(&my_device.temp, (int __user *)args);
        break;
    case CLEAR_EEPROM:
        eeprom_clear(my_device.eeprom);
        break;
    default:
        pr_err("Invalid command\n");
        return -EINVAL;
    }
    return 0;
}

static struct file_operations fops = {
    .read = my_read,
    .write = my_write,
    .open = my_open,
    .release = my_release,
    .unlocked_ioctl = my_ioctl,
    .owner = THIS_MODULE,
};

static int my_probe(struct platform_device *pdev)
{
    int status;
    printk(KERN_INFO "my_probe func called\n");
    status = alloc_chrdev_region(&dev_nr, 0, 1, "my_dev");
    if (status)
    {
        printk(KERN_ERR "Failed to allocate chrdev region\n");
        return status;
    }
    cdev_init(&my_cdev, &fops);
    status = cdev_add(&my_cdev, dev_nr, 1);
    if (status)
    {
        printk(KERN_ERR "Failed to add cdev\n");
        goto delete_chrdev;
    }
    my_class = class_create("my_class1");
    if (IS_ERR(my_class))
    {
        pr_err("Failed to create class\n");
        goto delete_cdev;
    }
    struct device *dev;
    dev = device_create(my_class, NULL, dev_nr, NULL, "my_device%d", 1);
    if (IS_ERR(dev))
    {
        pr_err("Failed to create device\n");
        goto delete_class;
    }
    my_device.temp = 25;
    led_init(&my_device.led);
    printk(KERN_INFO "Device created successfully -  mydevice1\n");
    printk(KERN_INFO "Major number is %d\n", MAJOR(dev_nr));
    printk(KERN_INFO "Minor number is %d\n", MINOR(dev_nr));
    return 0;


delete_class: 
    class_destroy(my_class);
    goto delete_cdev;
delete_cdev:
    cdev_del(&my_cdev);
    goto delete_chrdev;
delete_chrdev: 
    unregister_chrdev_region(dev_nr, 1);
    return status;
}
static void my_remove(struct platform_device *pdev)
{
    device_destroy(my_class, dev_nr);
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_nr, 1);
    printk(KERN_INFO "my_remove func called\n");
}

static struct platform_driver my_driver = {
    .probe = my_probe,
    .remove = my_remove,
    .driver = {
        .name = "my_dev",
    }};

static int __init my_driver_init(void)
{
    printk(KERN_INFO "Driver init func called\n");
    return platform_driver_register(&my_driver);
}

static void __exit my_driver_exit(void)
{
    printk(KERN_INFO "device remove function is called\n");
    platform_driver_unregister(&my_driver);
}

module_init(my_driver_init);
module_exit(my_driver_exit);

MODULE_LICENSE("GPL");