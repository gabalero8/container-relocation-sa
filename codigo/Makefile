CXX = g++
CXXFLAGS = -Wall -std=c++17

all: crp

crp: main.cpp crp.cpp sa.cpp crp.h
	$(CXX) $(CXXFLAGS) -o crp main.cpp crp.cpp sa.cpp

# Corre las 12 instancias. Cada una guarda su resultado en salidas/.
run: crp
	@for f in instancias/*.dat; do printf "%s: " $$f; ./crp $$f | grep -E "Greedy|Relocalizaciones|Tiempo" | tr '\n' ' '; echo; done

clean:
	rm -f crp *.o
