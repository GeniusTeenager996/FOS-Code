CODE-DIR = /home/yz/workspace/FOS/FOS-Code
LIBRARY-DIR = /home/yz/workspace/Library

FILE = Collect-HAL-Demo.c

# $(FILE:.c=)：去掉 .c 后缀
# 执行 shell 命令
# | tr 'A-Z' 'a-z' 转换大小写
TARGET = $(shell echo $(FILE:.c=) | tr 'A-Z' 'a-z')

SOURCE += $(FILE)


# 工具库
INCLUDE-DIR += -I$(LIBRARY-DIR)/Log  # 日志
SOURCE += $(LIBRARY-DIR)/Log/Log.c
INCLUDE-DIR += -I$(CODE-DIR)/Memory/Memory-Controller  # 存储器
SOURCE += $(CODE-DIR)/Memory/Memory-Controller/Memory-Controller.c

# 网络库
INCLUDE-DIR += -I$(CODE-DIR)/TCP/Server
SOURCE += $(CODE-DIR)/TCP/Server/TCP-Server.c
INCLUDE-DIR += -I$(CODE-DIR)/TCP/Client
SOURCE += $(CODE-DIR)/TCP/Client/TCP-Client.c

# HAL库
INCLUDE-DIR += -I$(CODE-DIR)/HAL/Interrupt  # Interrupt
SOURCE += $(CODE-DIR)/HAL/Interrupt/Interrupt-HAL.c
INCLUDE-DIR += -I$(CODE-DIR)/HAL/Collect  # Collect
SOURCE += $(CODE-DIR)/HAL/Collect/Collect-HAL.c

INCLUDE-DIR += -I$(CODE-DIR)/Model/Master-Packet  # Master-Packet
SOURCE += $(CODE-DIR)/Model/Master-Packet/Master-Packet.c


# Service库
INCLUDE-DIR += -I$(CODE-DIR)/Service/Temperature-Service
SOURCE += $(CODE-DIR)/Service/Temperature-Service/Temperature-Service.c


OBJECT = $(SOURCE:.c=.o)

MACRO ?= 

CFLAGS = -Wextra \
		-pthread \
		$(INCLUDE-DIR)

all: $(TARGET)

$(TARGET): $(OBJECT)
	$(CC) $(CFLAGS) -o $@ $^
# 	rm -f $(OBJECT)

# 自动编译每个 .o 文件
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 清理编译文件
clean:
	rm -f $(TARGET) $(OBJECT) $(OBJECT:.o=.d)

# 让 make 自动处理头文件依赖（包含 .d 文件）
-include $(OBJECT:.o=.d)

.PHONY: all clean