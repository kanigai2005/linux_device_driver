# Linux Platform Device Driver

A simple Linux Platform Device Driver developed as a learning project. The driver demonstrates the implementation of a character device with basic driver operations, IOCTL communication, sysfs interface, and asynchronous workqueue handling.

## Features Implemented

- Platform Device & Platform Driver
- Character Device Driver
- EEPROM simulation (Read / Write)
- LED control
- Temperature sensor simulation
- IOCTL interface
- Sysfs interface (`/sys/class/my_class1/my_device1/led`)
- Workqueue-based EEPROM erase operation

## Project Structure

```
driver.c      - Platform driver & character device
device.c      - Platform device registration
led.c         - LED control
temp.c        - Temperature sensor functions
eeprom.c      - EEPROM simulation
sysfs.c       - Sysfs attribute implementation
workqueue.c   - Workqueue implementation
user.c        - User-space test application
ioctl.h       - IOCTL command definitions
```

## Build

```bash
make
```

## Load Modules

```bash
sudo insmod device.ko
sudo insmod mydriver.ko
```

## Device Node

```
/dev/my_device1
```

## Sysfs Interface

Read LED state:

```bash
cat /sys/class/my_class1/my_device1/led
```

Write LED state:

```bash
echo 1 | sudo tee /sys/class/my_class1/my_device1/led
echo 0 | sudo tee /sys/class/my_class1/my_device1/led
```

## Remove Modules

```bash
sudo rmmod mydriver
sudo rmmod device
```

## Test

Compile the user application:

```bash
gcc user.c -o user
```

Run:

```bash
sudo ./user
```

## Status

✅ Platform Device & Driver

✅ Character Device

✅ EEPROM Read/Write

✅ LED Control

✅ Temperature Sensor

✅ IOCTL

✅ Sysfs

✅ Workqueue
