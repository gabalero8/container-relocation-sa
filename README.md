# Container Relocation Problem — Greedy + Simulated Annealing

[Español](#español) · [English](#english)

---

## Español

Proyecto del ramo **Inteligencia Artificial** (UTFSM, 2026-2). Resuelve la variante **restringida, estática y bidimensional** del *Container Relocation Problem* (CRP, también llamado *Blocks Relocation Problem*) con una heurística greedy y *Simulated Annealing*, implementados en C++.

### El problema

En un patio de contenedores los bloques están apilados y solo se puede sacar el que está arriba. Hay que retirarlos en un orden dado (1, 2, …, n), y cada vez que el siguiente está tapado hay que mover a otra pila los que tiene encima. Cada uno de esos movimientos es una **relocalización** improductiva de la grúa. El objetivo es **minimizar el número de relocalizaciones**. El problema es NP-hard (Caserta et al., 2012).

### Enfoque

- **Representación:** una solución es la secuencia de pilas destino de cada relocalización, en orden ("por turno"). En la variante restringida eso es lo único que se decide.
- **Decodificación con reparación:** la secuencia se simula. Si un destino no es válido o la secuencia se acaba, decide la regla **min-max** (Caserta et al., 2012). Así toda secuencia produce una solución factible.
- **Solución inicial:** heurística greedy min-max.
- **Simulated Annealing:**
  - Movimiento: se cambia un turno al azar a otra pila y **lo posterior lo rehace min-max** según el patio nuevo.
  - Temperatura inicial calibrada por muestreo (mediana de los empeoramientos de 100 vecinos).
  - Enfriamiento geométrico y término por temperatura final.

### Hallazgo principal

La primera versión del movimiento (cambiar un turno y **mantener** el resto de la secuencia) casi nunca mejoraba la solución greedy: en 10 de las 12 instancias **ningún** vecino de la solución inicial era mejor. Cambiar un turno temprano desordena todos los siguientes (**efecto en cadena**). Con el movimiento que rehace lo posterior, el SA mejora a min-max en todas las instancias no triviales.

### Resultados

12 instancias del benchmark de Caserta et al. (2012), 10 semillas cada una, en Linux (g++ 13):

| Instancia | Bloques | Min-max | SA (promedio) | Mejora |
|---|---|---|---|---|
| data3-3-1 | 9 | 6 | 6,0 | 0 % (óptimo conocido) |
| data4-5-3 | 20 | 13 | 13,0 | 0 % |
| data5-6-9 | 30 | 27 | 25,0 | 7,4 % |
| data6-6-3 | 36 | 40 | 34,4 | 14,0 % |
| data5-9-25 | 45 | 37 | 35,7 | 3,5 % |
| data5-10-33 | 50 | 37 | 35,0 | 5,4 % |
| data6-10-7 | 60 | 56 | 54,0 | 3,6 % |
| data10-6-9 | 60 | 112 | 98,8 | 11,8 % |
| data10-6-36 | 60 | 128 | 94,5 | 26,2 % |
| data10-10-8 | 100 | 144 | 124,3 | 13,7 % |
| data10-10-17 | 100 | 170 | 152,3 | 10,4 % |
| data10-10-25 | 100 | 149 | 126,6 | 15,0 % |

Cada corrida tarda menos de 1 segundo.

### Cómo usarlo

Requiere Linux con `g++` (C++17) y `make`.

```
cd codigo
make                                     # compila
./crp instancias/data10-6-9.dat          # una instancia
./crp instancias/data10-6-9.dat -s 7 -m orig -p 0.5 -a 0.99 -l 2   # con parámetros
make run                                 # las 12 instancias
make experimentos                        # todos los experimentos (CSV)
make clean
```

El detalle de las flags y del formato de salida está en [`codigo/README.md`](codigo/README.md).

### Estructura

```
codigo/
  crp.h, crp.cpp      lectura de instancias, min-max y decodificación
  sa.cpp              Simulated Annealing
  main.cpp            programa principal, flags y salida
  instancias/         12 instancias del benchmark
  salidas/            soluciones con la configuración por defecto
  experimentos/       script de experimentos, medición del vecindario y resultados (CSV)
informe/              informe en LaTeX y PDF
```

### Referencias principales

- Caserta, M., Schwarze, S., & Voß, S. (2012). A mathematical formulation and complexity considerations for the blocks relocation problem. *European Journal of Operational Research*, 219(1), 96–104.
- Zehendner, E., Caserta, M., Feillet, D., Schwarze, S., & Voß, S. (2015). An improved mathematical formulation for the blocks relocation problem. *European Journal of Operational Research*, 245(2), 415–422.
- Gulić, M., Maglić, L., Krljan, T., & Maglić, L. (2022). Solving the Container Relocation Problem by Using a Metaheuristic Genetic Algorithm. *Applied Sciences*, 12(15), 7397.

**Autor:** Gabriel Lira

---

## English

Project for the **Artificial Intelligence** course (UTFSM, 2026-2). It solves the **restricted, static, two-dimensional** variant of the *Container Relocation Problem* (CRP, also known as the *Blocks Relocation Problem*) with a greedy heuristic and *Simulated Annealing*, implemented in C++.

### The problem

Containers in a yard are stacked, and only the top one of each stack can be taken. They must be retrieved in a given order (1, 2, …, n). Whenever the next one is buried, the containers above it have to be moved to other stacks. Each of those moves is an unproductive crane **relocation**. The goal is to **minimize the number of relocations**. The problem is NP-hard (Caserta et al., 2012).

### Approach

- **Representation:** a solution is the sequence of destination stacks of each relocation, in order. In the restricted variant this is the only decision to make.
- **Decoding with repair:** the sequence is simulated. If a destination is invalid or the sequence runs out, the **min-max** rule (Caserta et al., 2012) decides. Every sequence therefore yields a feasible solution.
- **Initial solution:** greedy min-max heuristic.
- **Simulated Annealing:**
  - Move: change one random position to another stack, and **min-max rebuilds everything after it** according to the new yard.
  - Initial temperature calibrated by sampling (median worsening of 100 neighbors).
  - Geometric cooling and stopping at a final temperature.

### Main finding

The first version of the move (change one position and **keep** the rest of the sequence) almost never improved the greedy solution: in 10 of the 12 instances **none** of the initial solution's neighbors was better. Changing an early position scrambles all the following ones (**cascade effect**). With the move that rebuilds the rest, SA improves on min-max in every non-trivial instance.

### Results

12 instances from the Caserta et al. (2012) benchmark, 10 seeds each, on Linux (g++ 13):

| Instance | Blocks | Min-max | SA (mean) | Improvement |
|---|---|---|---|---|
| data3-3-1 | 9 | 6 | 6.0 | 0% (known optimum) |
| data4-5-3 | 20 | 13 | 13.0 | 0% |
| data5-6-9 | 30 | 27 | 25.0 | 7.4% |
| data6-6-3 | 36 | 40 | 34.4 | 14.0% |
| data5-9-25 | 45 | 37 | 35.7 | 3.5% |
| data5-10-33 | 50 | 37 | 35.0 | 5.4% |
| data6-10-7 | 60 | 56 | 54.0 | 3.6% |
| data10-6-9 | 60 | 112 | 98.8 | 11.8% |
| data10-6-36 | 60 | 128 | 94.5 | 26.2% |
| data10-10-8 | 100 | 144 | 124.3 | 13.7% |
| data10-10-17 | 100 | 170 | 152.3 | 10.4% |
| data10-10-25 | 100 | 149 | 126.6 | 15.0% |

Each run takes under 1 second.

### Usage

Requires Linux with `g++` (C++17) and `make`.

```
cd codigo
make                                     # build
./crp instancias/data10-6-9.dat          # one instance
./crp instancias/data10-6-9.dat -s 7 -m orig -p 0.5 -a 0.99 -l 2   # with parameters
make run                                 # all 12 instances
make experimentos                        # all experiments (CSV)
make clean
```

Flags and output format are described (in Spanish) in [`codigo/README.md`](codigo/README.md).

### Structure

```
codigo/
  crp.h, crp.cpp      instance reading, min-max and decoding
  sa.cpp              Simulated Annealing
  main.cpp            main program, flags and output
  instancias/         12 benchmark instances
  salidas/            solutions with the default configuration
  experimentos/       experiment script, neighborhood measurement and results (CSV)
informe/              report in LaTeX and PDF (Spanish)
```

### Main references

- Caserta, M., Schwarze, S., & Voß, S. (2012). A mathematical formulation and complexity considerations for the blocks relocation problem. *European Journal of Operational Research*, 219(1), 96–104.
- Zehendner, E., Caserta, M., Feillet, D., Schwarze, S., & Voß, S. (2015). An improved mathematical formulation for the blocks relocation problem. *European Journal of Operational Research*, 245(2), 415–422.
- Gulić, M., Maglić, L., Krljan, T., & Maglić, L. (2022). Solving the Container Relocation Problem by Using a Metaheuristic Genetic Algorithm. *Applied Sciences*, 12(15), 7397.

**Author:** Gabriel Lira
