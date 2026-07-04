obj-m += mydriver.o
obj-m += device.o

mydriver-objs := driver.o led.o temp.o eeprom.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean