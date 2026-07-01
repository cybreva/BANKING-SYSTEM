CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TARGET = BANK
SOURCES = MAIN.cpp $(wildcard src/*.cpp)

all:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run:
	./$(TARGET)

clean:
	rm -f $(TARGET)
