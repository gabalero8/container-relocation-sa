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

| Bandera | Qué es | Valores | Por defecto |
|---|---|---|---|
| `-s` | semilla del generador aleatorio (misma semilla = mismo resultado) | entero | `1` |
| `-m` | movimiento: `b` = cambia un turno y lo posterior lo decide min-max, `orig` = cambia un turno y mantiene el resto | `b` / `orig` (da lo mismo mayúscula o minúscula) | `b` |
| `-p` | P0: probabilidad de aceptar el empeoramiento típico al inicio (con ella se calcula T0) | entre 0 y 1 | `0.8` |
| `-a` | alfa: factor de enfriamiento (`T = alfa * T`) | entre 0 y 1 | `0.95` |

Ejemplos:

```
./crp instancias/data10-6-9.dat -s 7
./crp instancias/data10-6-9.dat -m orig
./crp instancias/data10-6-9.dat -s 3 -p 0.5 -a 0.99
```

Si una bandera o un valor no es válido, el programa lo avisa y termina sin correr.

Las 12 instancias de una vez:

```
make run
```

`make run` usa los parámetros por defecto y muestra en pantalla, por instancia, el resultado del greedy, el del SA y el tiempo. El detalle de cada una queda en `salidas/<instancia>.txt`.

## Limpiar

```
make clean
```

Borra el ejecutable. No borra los resultados de `salidas/`.

## Formato de salida

Se muestra en pantalla y se guarda en `salidas/<instancia>.txt`:

```
Instancia: data3-3-1
Movimiento: B, semilla: 1, P0: 0.8, alfa: 0.95, T0: 4.48142
Greedy (solucion inicial): 6
Relocalizaciones: 6
Tiempo: 1.95 ms
Lista: S3 S3 S2 S2 S2 S1
Movimientos (bloque origen destino):
5 S2 S3
6 S2 S3
...
```

- **Primera línea de parámetros:** con qué configuración se corrió y el T0 calculado.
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
| `Makefile` | `make`, `make run`, `make clean` |
| `instancias/` | las 12 instancias del curso |
| `salidas/` | resultados (uno por instancia) |
