CXX = g++
CXXFLAGS = -std=c++17 -O2

all: code

code: solution.cpp
	$(CXX) $(CXXFLAGS) -o code solution.cpp

clean:
	rm -f code

.PHONY: all clean

