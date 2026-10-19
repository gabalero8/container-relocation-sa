CXX = g++
CXXFLAGS = -Wall -std=c++17

all: crp

crp: main.cpp crp.cpp crp.h
	$(CXX) $(CXXFLAGS) -o crp main.cpp crp.cpp

clean:
	rm -f crp *.o
