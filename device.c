// device.c

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/init.h>

static struct platform_device *pdev;

static int device_init(void)
{
    int ret;
    pdev = platform_device_alloc("my_dev", -1);
    if (!pdev)
    {
        printk(KERN_ERR "Failed to allocate platform device\n");
        return -ENOMEM;
    }
    printk(KERN_INFO "Platform device allocated successfully\n");
    ret = platform_device_add(pdev);
    if (ret)
    {
        printk(KERN_ERR "Failed to add platform device\n");
        platform_device_put(pdev);
        return ret;
    }
    printk(KERN_INFO "Platform device added successfully\n");
    return ret;
}

static void device_exit(void)
{
    if (pdev)
    {
        platform_device_unregister(pdev);
    }
    printk(KERN_INFO "Platform device unregistered successfully\n");
}

module_init(device_init);
module_exit(device_exit);

MODULE_LICENSE("GPL");