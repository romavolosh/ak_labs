obj-m += hello1.o
obj-m += hello2.o

ccflags-y += -g -I$(src)/inc

KDIR ?= /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean
