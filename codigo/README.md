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

Una instancia:

```
./crp instancias/data3-3-1.dat
```

Las 12 instancias de una vez:

```
make run
```

`make run` muestra en pantalla las relocalizaciones de cada instancia. El detalle de cada una queda en `salidas/<instancia>.txt`.

## Limpiar

```
make clean
```

Borra el ejecutable. No borra los resultados de `salidas/`.

## Formato de salida

Se muestra en pantalla y se guarda en `salidas/<instancia>.txt`:

```
Instancia: data3-3-1
Relocalizaciones: 6
Tiempo: 0.013 ms
Lista: S3 S3 S2 S2 S2 S1
Movimientos (bloque origen destino):
5 S2 S3
6 S2 S3
...
```

- **Relocalizaciones:** número de relocalizaciones de la solución (función objetivo).
- **Tiempo:** lo que tarda en resolver (sin contar la lectura del archivo).
- **Lista:** pila destino de cada relocalización, en orden.
- **Movimientos:** cada relocalización, en orden.
- Las pilas se numeran S1..Sm.

## Archivos

| Archivo | Contenido |
|---|---|
| `crp.h` | structs `Patio` y `Movimiento`, declaraciones |
| `crp.cpp` | lectura de instancia, regla min-max y `decodificar` |
| `main.cpp` | programa principal y escritura de salida |
| `Makefile` | `make`, `make run`, `make clean` |
| `instancias/` | las 12 instancias del curso |
| `salidas/` | resultados (uno por instancia) |
