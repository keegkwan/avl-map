CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
TARGET = avl-map
SRC = $(wildcard src/*.cpp)
HEADERS = $(wildcard src/*.h)

.PHONY: all test clean
all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

test_avl: tests/test_avl.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -Isrc tests/test_avl.cpp -o $@

test: $(TARGET) test_avl
	./test_avl
	./$(TARGET)

clean:
	rm -f $(TARGET) test_avl
