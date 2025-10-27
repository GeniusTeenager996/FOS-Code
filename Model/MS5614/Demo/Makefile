CODE-DIR = /home/yz/workspace/FOS/FOS-Code
LIBRARY-DIR = /home/yz/workspace/Library

FILE = MS5614-Demo.c

# $(FILE:.c=)：去掉 .c 后缀
# 执行 shell 命令
# | tr 'A-Z' 'a-z' 转换大小写
TARGET = $(shell echo $(FILE:.c=) | tr 'A-Z' 'a-z')

SOURCE += $(FILE)


# 工具库
INCLUDE-DIR += -I$(LIBRARY-DIR)/Log  # 日志
SOURCE += $(LIBRARY-DIR)/Log/Log.c

# Model库
INCLUDE-DIR += -I$(CODE-DIR)/Model/MS5614
SOURCE += $(CODE-DIR)/Model/MS5614/MS5614.c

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