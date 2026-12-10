# Proyecto IA 2026-2: Container Relocation Problem (CRP) restringido

- **Técnica asignada:** Greedy + Simulated Annealing
- **Alumno:** Gabriel Lira (202373054-8)

## Requisitos

Linux con `g++` (C++17) y `make`.

## Compilar

```
make
```

Genera el ejecutable `crp`.

## Ejecutar

Una instancia (con todos los parámetros por defecto):

```
./crp instancias/data3-3-1.dat
```

Parte de la solución greedy (min-max) y la mejora con Simulated Annealing.

### Parámetros (opcionales)

Se ponen después del archivo, en cualquier orden. Los que no se pongan quedan con su valor por defecto.

| Flag | Qué es | Valores | Por defecto |
|---|---|---|---|
| `-s` | semilla del generador aleatorio (misma semilla = mismo resultado) | entero | `1` |
| `-m` | movimiento: `b` = movimiento B del informe (con reconstrucción: cambia un turno y lo posterior lo decide min-max), `orig` = movimiento A del informe (puntual: cambia un turno y mantiene el resto) | `b` / `orig` (da lo mismo mayúscula o minúscula) | `b` |
| `-p` | P0: probabilidad de aceptar el empeoramiento típico al inicio (con ella se calcula T0) | entre 0 y 1 | `0.8` |
| `-a` | alfa: factor de enfriamiento (`T = alfa * T`) | entre 0 y 1 | `0.95` |
| `-l` | factorL: iteraciones por temperatura = factorL × largo de la lista greedy | mayor que 0 | `1` |

Ejemplos:

```
./crp instancias/data10-6-9.dat -s 7
./crp instancias/data10-6-9.dat -m orig
./crp instancias/data10-6-9.dat -s 3 -p 0.5 -a 0.99
./crp instancias/data10-6-9.dat -l 2
```

Si una flag o un valor no es válido, el programa lo avisa y termina sin correr.

Las 12 instancias de una vez:

```
make run
```

`make run` usa los parámetros por defecto y muestra en pantalla, por instancia, el resultado del greedy, el del SA y el tiempo. El detalle de cada una queda en `salidas/<instancia>.txt`.

## Experimentos del informe

```
make experimentos
```

Corre el SA con 7 configuraciones (la base y variando un parámetro a la vez: P0 0.5 y 0.2, alfa 0.90 y 0.99, factorL 0.5 y 2), con los dos movimientos, en las 12 instancias y con 10 semillas (1.680 corridas, unos 15-25 minutos). También mide el vecindario de la solución greedy con `experimentos/vecindad`. Los resultados quedan en `experimentos/resultados/`:

| Archivo | Contenido |
|---|---|
| `parametros.csv` | una fila por corrida: instancia, configuración, movimiento, semilla, greedy, resultado del SA, T0, evaluaciones y tiempo |
| `vecindad_tramos.csv` | vecinos de la solución greedy que mejoran, empatan o empeoran, según la posición del turno cambiado |
| `vecindad_empeoran.csv` | de los vecinos que empeoran, cuántos lo hacen en +1, +2, ... |
| `figuras.pdf` | figura del informe (vecindario por tramo y mejora por configuración) |
| `figuras.png` | la misma figura en PNG, para el README principal |

Las figuras se generan aparte (no están dentro de `make experimentos` porque requiere matplotlib):

```
python3 -m pip install matplotlib    # una sola vez
python3 experimentos/graficos.py
```

Los resultados del informe se obtuvieron en Linux con g++ 13. Con la misma semilla, otro Linux con g++ da las mismas relocalizaciones (los tiempos dependen del computador).

## Limpiar

```
make clean
```

Borra los ejecutables. No borra los resultados de `salidas/` ni de `experimentos/resultados/`.

## Formato de salida

Se muestra en pantalla y se guarda en `salidas/<instancia>.txt`:

```
Instancia: data3-3-1
Movimiento: B, semilla: 1, P0: 0.8, alfa: 0.95, factorL: 1, T0: 4.48142, evaluaciones: 461
Greedy (solucion inicial): 6
Relocalizaciones: 6
Tiempo: 1.95 ms
Lista: S3 S3 S2 S2 S2 S1
Movimientos (bloque origen destino):
5 S2 S3
6 S2 S3
...
```

- **Primera línea de parámetros:** con qué configuración se corrió, el T0 calculado y cuántas soluciones se evaluaron.
- **Greedy:** relocalizaciones de la solución inicial (min-max).
- **Relocalizaciones:** relocalizaciones de la mejor solución encontrada por el SA (función objetivo).
- **Tiempo:** lo que tarda el SA (sin contar la lectura del archivo).
- **Lista:** pila destino de cada relocalización, en orden.
- **Movimientos:** cada relocalización, en orden.
- Las pilas se numeran S1..Sm.
- El archivo de salida se sobrescribe en cada ejecución de esa instancia.

## Archivos

| Archivo | Contenido |
|---|---|
| `crp.h` | structs `Patio`, `Movimiento` y `Parametros`, declaraciones |
| `crp.cpp` | lectura de instancia, regla min-max y `decodificar` |
| `sa.cpp` | Simulated Annealing: vecino, cálculo de T0 y ciclo principal |
| `main.cpp` | programa principal y escritura de salida |
| `Makefile` | `make`, `make run`, `make experimentos`, `make clean` |
| `experimentos/` | `correr.sh` (corre los experimentos), `vecindad.cpp` (mide el vecindario), `graficos.py` (genera la figura) y `resultados/` |
| `instancias/` | las 12 instancias del curso |
| `salidas/` | resultados (uno por instancia) |
