CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = program

SOURCES = main.cpp MLL.cpp utility.cpp

all:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
