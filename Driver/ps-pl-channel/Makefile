KERNEL-DIR := /home/yz/workspace/QKD/QKD-System/linux-kernel

obj-m := ps-pl-channel.o

# 添加链接库
EXTRA_CFLAGS += -Wl,--no-as-needed -lgcc

all:
	make -C $(KERNEL-DIR) M=$(shell pwd) modules && \
	find . -type f \( -name '*.mod' -o -name '*.mod.c' -o -name '*.symvers' -o -name '*.cmd' -o -name '*.order' -o -name '*.o' \) \
	-exec rm -f {} +

clean:
	make -C $(KERNEL-DIR) M=$(shell pwd) clean

