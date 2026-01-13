CXX      := g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic -O0 -g
TARGET   := trash_compactor
SRC      := src/main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
