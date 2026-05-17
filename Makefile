# Makefile for Simple Grammar Compiler

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
LDFLAGS = 

# 源文件
SOURCES = main.cpp SymTable.cpp Scanner.cpp Parser.cpp Semantic.cpp \
          Optimizer.cpp CodeGen.cpp Grammar.cpp Test.cpp UI.cpp
HEADERS = Global.h SymTable.h Scanner.h Parser.h Semantic.h \
          Optimizer.h CodeGen.h Grammar.h Test.h UI.h

# 目标文件
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = compiler

# 默认目标
all: $(TARGET)

# 生成可执行文件
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# 编译源文件
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清理目标文件
clean:
	rm -f $(OBJECTS)

# 完全清理
distclean: clean
	rm -f $(TARGET)

# 编译并运行测试
test: $(TARGET)
	./$(TARGET) --test

# 显示帮助
help:
	@echo "Makefile targets:"
	@echo "  all      - Build the compiler (default)"
	@echo "  clean    - Remove object files"
	@echo "  distclean - Remove all generated files"
	@echo "  test     - Build and run tests"
	@echo "  help     - Show this help message"

# 虚假目标
.PHONY: all clean distclean test help
