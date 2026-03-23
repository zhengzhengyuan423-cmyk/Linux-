TARGET = process_pool

# 默认生成目标
$(TARGET): main.cpp
	g++ -o $@ $^

# 清理指令
.PHONY: clean
clean:
	rm -f $(TARGET)

.PHONY: run
run:
	./$(TARGET)