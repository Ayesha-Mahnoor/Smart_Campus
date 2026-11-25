CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -g
SRC      = $(wildcard src/*.cpp)
TARGET   = campus

all: $(TARGET)

$(TARGET): $(SRC) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all run clean
