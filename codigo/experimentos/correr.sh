#!/bin/bash
# Corre todos los experimentos del informe y guarda los resultados en CSV.
# Se corre desde la carpeta codigo/:   bash experimentos/correr.sh
# (los resultados del informe se obtuvieron en Linux con g++ 13)
#
# Genera en experimentos/resultados/:
#   parametros.csv      SA con 7 configuraciones x 2 movimientos x 12 instancias x 10 semillas
#                       (configuracion base + variar un parametro a la vez)
#   vecindad_tramos.csv vecindario de la solucion greedy por tramo de posicion (ambos movimientos)
#   vecindad_empeoran.csv cuanto empeoran los vecinos que empeoran (ambos movimientos)

set -e
make
make vecindad
mkdir -p experimentos/resultados
R=experimentos/resultados

# configuraciones: nombre y flags. La base es P0 0.8, alfa 0.95, factorL 1.
CONFIGS=(
  "base|"
  "P0=0.5|-p 0.5"
  "P0=0.2|-p 0.2"
  "alfa=0.90|-a 0.90"
  "alfa=0.99|-a 0.99"
  "L=0.5|-l 0.5"
  "L=2|-l 2"
)
SEMILLAS=$(seq 1 10)

echo "instancia,n,m,config,mov,P0,alfa,factorL,semilla,greedy,reloc,T0,evaluaciones,ms" > $R/parametros.csv
for f in instancias/*.dat; do
  nombre=$(basename $f .dat)
  for c in "${CONFIGS[@]}"; do
    config=${c%%|*}
    flags=${c#*|}
    for mov in b orig; do
      for s in $SEMILLAS; do
        out=$(./crp $f -s $s -m $mov $flags)
        n=$(echo "$out" | grep "^m = " | sed 's/.*n = \([0-9]*\),.*/\1/')
        m=$(echo "$out" | grep "^m = " | sed 's/m = \([0-9]*\),.*/\1/')
        P0=$(echo "$out" | grep "^Movimiento:" | sed 's/.*P0: \([0-9.]*\),.*/\1/')
        alfa=$(echo "$out" | grep "^Movimiento:" | sed 's/.*alfa: \([0-9.]*\),.*/\1/')
        fL=$(echo "$out" | grep "^Movimiento:" | sed 's/.*factorL: \([0-9.]*\).*/\1/')
        greedy=$(echo "$out" | grep "^Greedy" | awk '{print $NF}')
        reloc=$(echo "$out" | grep "^Relocalizaciones" | awk '{print $2}')
        T0=$(echo "$out" | grep "^T0" | awk '{print $2}')
        ev=$(echo "$out" | grep "^Evaluaciones" | awk '{print $2}')
        ms=$(echo "$out" | grep "^Tiempo" | awk '{print $2}')
        echo "$nombre,$n,$m,$config,$mov,$P0,$alfa,$fL,$s,$greedy,$reloc,$T0,$ev,$ms" >> $R/parametros.csv
        echo "$nombre  $config  mov=$mov  semilla=$s  ->  greedy $greedy, SA $reloc  ($ms ms)"
      done
    done
  done
done

echo "instancia,greedy,mov,tramo,desde,hasta,vecinos,mejoran,empatan,empeoran,delta_promedio" > $R/vecindad_tramos.csv
echo "instancia,mov,delta,cantidad" > $R/vecindad_empeoran.csv
for f in instancias/*.dat; do
  ./experimentos/vecindad $f tramos >> $R/vecindad_tramos.csv
  ./experimentos/vecindad $f empeoran >> $R/vecindad_empeoran.csv
done

# dejar salidas/ con la configuracion por defecto (las corridas de arriba la sobrescriben)
make run > /dev/null
echo "Resultados en $R/"
