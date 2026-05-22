# 编译目标
TARGET = test

# 编译器及参数
CC = g++
CFLAGS = -std=c++11 -Wall -pthread

# 源文件
SRC = main.cpp

# 规则
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

# 清理规则
.PHONY: clean
clean:
	rm -f $(TARGET)