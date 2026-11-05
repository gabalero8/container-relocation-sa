CXX = g++
CXXFLAGS = -Wall -std=c++17

# run, experimentos y clean no son archivos (ademas existe la carpeta experimentos/)
.PHONY: all run experimentos clean

all: crp

crp: main.cpp crp.cpp sa.cpp crp.h
	$(CXX) $(CXXFLAGS) -o crp main.cpp crp.cpp sa.cpp

# Corre las 12 instancias. Cada una guarda su resultado en salidas/.
run: crp
	@for f in instancias/*.dat; do printf "%s: " $$f; ./crp $$f | grep -E "Greedy|Relocalizaciones|Tiempo" | tr '\n' ' '; echo; done

# Corre todos los experimentos del informe (ver experimentos/correr.sh).
# Deja los resultados en experimentos/resultados/ (tarda unos 15-25 minutos).
experimentos: crp vecindad
	bash experimentos/correr.sh

# Programa de medicion del vecindario (lo usa experimentos/correr.sh).
vecindad: experimentos/vecindad.cpp crp.cpp crp.h
	$(CXX) $(CXXFLAGS) -o experimentos/vecindad experimentos/vecindad.cpp crp.cpp

clean:
	rm -f crp *.o experimentos/vecindad
