# CC = gcc

QKR-DIR = /home/yz/workspace/QKD/QKR
QKD-DIR = /home/yz/workspace/QKD/QKD-App

FILE = TCP-Client-Demo.c

TARGET = client

SOURCE += $(FILE)

# 网络库
INCLUDE-DIR += -I$(QKD-DIR)/TCP
SOURCE += $(QKD-DIR)/TCP/Client/TCP-Client.c

# 工具库
INCLUDE-DIR += -I$(QKR-DIR)/Tool

OBJECT = $(SOURCE:.c=.o)

CFLAGS += -Wextra
CFLAGS += -pthread
CFLAGS += $(INCLUDE-DIR)

LDFLAGS += -lpthread	# 链接 POSIX 线程库 


all: $(TARGET)

$(TARGET): $(OBJECT)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECT) $(OBJECT:.o=.d)

-include $(OBJECT:.o=.d)

.PHONY: all clean