# CC = gcc

QKD-DIR = /home/yz/workspace/QKD/QKD-App

FILE = TCP-Server-Demo.c

TARGET = server

SOURCE += $(FILE)

# 网络库
INCLUDE-DIR += -I$(QKD-DIR)/TCP
SOURCE += $(QKD-DIR)/TCP/Server/TCP-Server.c

OBJECT = $(SOURCE:.c=.o)

CFLAGS += -Wextra
CFLAGS += -pthread
CFLAGS += $(INCLUDE-DIR)

LDFLAGS += -lpthread  # 链接 POSIX 线程库


all: $(TARGET)

$(TARGET): $(OBJECT)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECT) $(OBJECT:.o=.d)

-include $(OBJECT:.o=.d)

.PHONY: all clean