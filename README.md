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

La primera versión del movimiento (**A**: cambiar un turno y **mantener** el resto de la secuencia) casi nunca mejoraba la solución greedy: en 10 de las 12 instancias **ningún** vecino de la solución inicial era mejor. Al cambiar un turno temprano, los turnos siguientes pueden pasar a mover otros contenedores (**efecto en cadena**). Con el movimiento **B**, que rehace lo posterior con min-max, el SA mejora a min-max en 10 de las 12 instancias, con las 10 semillas.

![Vecindario y configuraciones](codigo/experimentos/resultados/figuras.png)

*(a) Cuánto empeora en promedio un vecino de la solución greedy según el tramo de la secuencia donde se hace el cambio (promedio de las 12 instancias). (b) Mejora promedio del SA sobre min-max con cada configuración de parámetros, ordenadas por evaluaciones promedio con B.*

### Resultados

12 instancias del benchmark de Caserta et al. (2012), 10 semillas cada una, con la configuración base (P0 = 0,8, α = 0,95, factor de L = 1), en Linux (g++ 13). Las columnas del SA son el promedio de las 10 semillas:

| Instancia | Bloques | Min-max | SA con A | SA con B | Mejora con B |
|---|---|---|---|---|---|
| data3-3-1 | 9 | 6 | 6,0 | 6,0 | 0 % (óptimo conocido) |
| data4-5-3 | 20 | 13 | 13,0 | 13,0 | 0 % |
| data5-6-9 | 30 | 27 | 27,0 | 25,0 | 7,4 % |
| data6-6-3 | 36 | 40 | 38,6 | 34,4 | 14,0 % |
| data5-9-25 | 45 | 37 | 37,0 | 35,7 | 3,5 % |
| data5-10-33 | 50 | 37 | 37,0 | 35,0 | 5,4 % |
| data6-10-7 | 60 | 56 | 56,0 | 54,0 | 3,6 % |
| data10-6-9 | 60 | 112 | 111,5 | 98,8 | 11,8 % |
| data10-6-36 | 60 | 128 | 112,6 | 94,5 | 26,2 % |
| data10-10-8 | 100 | 144 | 144,0 | 124,3 | 13,7 % |
| data10-10-17 | 100 | 170 | 170,0 | 152,3 | 10,4 % |
| data10-10-25 | 100 | 149 | 149,0 | 126,6 | 15,0 % |

Con B y la configuración base, cada corrida tarda menos de 1 segundo.

### Experimentos

En total se hicieron 1.680 ejecuciones: 7 configuraciones (la base y variando un parámetro a la vez) × 2 movimientos × 12 instancias × 10 semillas.

- Según la configuración, B mejora a min-max entre un 8,6 % y un 10,3 % en promedio, y A entre un 0,9 % y un 2,8 %.
- α = 0,99 logra la mayor mejora (10,3 %), pero con unas 5 veces más evaluaciones que la base.
- En data3-3-1 el SA llega al óptimo conocido (6).

El detalle se encuentra en el [informe](informe/main.pdf).

### Cómo usarlo

Requiere `g++` (C++17) y `make`. Los resultados se obtuvieron en Linux con g++ 13. En macOS también compila, pero con la misma semilla se obtienen otros resultados, porque su biblioteca estándar genera otros números aleatorios.

```
cd codigo
make                                     # compila
./crp instancias/data10-6-9.dat          # una instancia
./crp instancias/data10-6-9.dat -s 7 -m orig -p 0.5 -a 0.99 -l 2   # con parámetros
make run                                 # las 12 instancias
make experimentos                        # todos los experimentos (CSV)
make clean
```

El detalle de las flags y del formato de salida se encuentra en [`codigo/README.md`](codigo/README.md).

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
LICENSE               licencia MIT
```

### Referencias principales

- Caserta, M., Schwarze, S., & Voß, S. (2012). A mathematical formulation and complexity considerations for the blocks relocation problem. *European Journal of Operational Research*, 219(1), 96–104.
- Zehendner, E., Caserta, M., Feillet, D., Schwarze, S., & Voß, S. (2015). An improved mathematical formulation for the blocks relocation problem. *European Journal of Operational Research*, 245(2), 415–422.
- Gulić, M., Maglić, L., Krljan, T., & Maglić, L. (2022). Solving the Container Relocation Problem by Using a Metaheuristic Genetic Algorithm. *Applied Sciences*, 12(15), 7397.

### Licencia

El código está bajo la licencia [MIT](LICENSE). Las instancias de `codigo/instancias/` son del *benchmark* de Caserta et al. (2012) y no están cubiertas por esta licencia.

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

The first version of the move (**A**: change one position and **keep** the rest of the sequence) almost never improved the greedy solution: in 10 of the 12 instances **none** of the initial solution's neighbors was better. After an early change, the following positions may end up moving different containers (**cascade effect**). With move **B**, which rebuilds the rest with min-max, SA improves on min-max in 10 of the 12 instances, with all 10 seeds.

![Neighborhood and configurations](codigo/experimentos/resultados/figuras.png)

*(a) Average worsening of a neighbor of the greedy solution, by the segment of the sequence where the change is made (average over the 12 instances). (b) Average improvement of SA over min-max for each parameter configuration, sorted by average evaluations with B. Labels are in Spanish: "Tramo del turno cambiado" = segment of the changed position, "ev." = evaluations.*

### Results

12 instances from the Caserta et al. (2012) benchmark, 10 seeds each, with the base configuration (P0 = 0.8, α = 0.95, L factor = 1), on Linux (g++ 13). The SA columns are the mean over the 10 seeds:

| Instance | Blocks | Min-max | SA with A | SA with B | Improvement with B |
|---|---|---|---|---|---|
| data3-3-1 | 9 | 6 | 6.0 | 6.0 | 0% (known optimum) |
| data4-5-3 | 20 | 13 | 13.0 | 13.0 | 0% |
| data5-6-9 | 30 | 27 | 27.0 | 25.0 | 7.4% |
| data6-6-3 | 36 | 40 | 38.6 | 34.4 | 14.0% |
| data5-9-25 | 45 | 37 | 37.0 | 35.7 | 3.5% |
| data5-10-33 | 50 | 37 | 37.0 | 35.0 | 5.4% |
| data6-10-7 | 60 | 56 | 56.0 | 54.0 | 3.6% |
| data10-6-9 | 60 | 112 | 111.5 | 98.8 | 11.8% |
| data10-6-36 | 60 | 128 | 112.6 | 94.5 | 26.2% |
| data10-10-8 | 100 | 144 | 144.0 | 124.3 | 13.7% |
| data10-10-17 | 100 | 170 | 170.0 | 152.3 | 10.4% |
| data10-10-25 | 100 | 149 | 149.0 | 126.6 | 15.0% |

With B and the base configuration, each run takes under 1 second.

### Experiments

1,680 runs in total: 7 configurations (the base one and varying one parameter at a time) × 2 moves × 12 instances × 10 seeds.

- Depending on the configuration, B improves on min-max by 8.6% to 10.3% on average, and A by 0.9% to 2.8%.
- α = 0.99 gives the largest improvement (10.3%), but with about 5 times the evaluations of the base configuration.
- On data3-3-1 SA reaches the known optimum (6).

Details can be found in the [report](informe/main.pdf) (in Spanish).

### Usage

Requires `g++` (C++17) and `make`. The results were obtained on Linux with g++ 13. The code also compiles on macOS, but the same seed gives different results there, because its standard library generates different random numbers.

```
cd codigo
make                                     # build
./crp instancias/data10-6-9.dat          # one instance
./crp instancias/data10-6-9.dat -s 7 -m orig -p 0.5 -a 0.99 -l 2   # with parameters
make run                                 # all 12 instances
make experimentos                        # all experiments (CSV)
make clean
```

Details on flags and output format can be found (in Spanish) in [`codigo/README.md`](codigo/README.md).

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
LICENSE               MIT license
```

### Main references

- Caserta, M., Schwarze, S., & Voß, S. (2012). A mathematical formulation and complexity considerations for the blocks relocation problem. *European Journal of Operational Research*, 219(1), 96–104.
- Zehendner, E., Caserta, M., Feillet, D., Schwarze, S., & Voß, S. (2015). An improved mathematical formulation for the blocks relocation problem. *European Journal of Operational Research*, 245(2), 415–422.
- Gulić, M., Maglić, L., Krljan, T., & Maglić, L. (2022). Solving the Container Relocation Problem by Using a Metaheuristic Genetic Algorithm. *Applied Sciences*, 12(15), 7397.

### License

The code is released under the [MIT](LICENSE) license. The instances in `codigo/instancias/` come from the Caserta et al. (2012) benchmark and are not covered by this license.

**Author:** Gabriel Lira
