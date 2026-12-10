# Genera las figuras del informe a partir de los CSV de experimentos/resultados/.
# Se puede correr desde cualquier carpeta (despues de make experimentos), por ejemplo desde codigo/:
#   python3 experimentos/graficos.py
# Requiere matplotlib. Deja figuras.pdf (informe) y figuras.png (README) en experimentos/resultados/.
#
# (a) empeoramiento promedio de los vecinos del greedy por tramo, original vs B
# (b) % de mejora de cada configuracion con ambos movimientos, ordenadas por evaluaciones con B

import csv
import os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

# carpeta resultados/ que esta junto a este script
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), "resultados") + "/"
AZUL = "#2a78d6"     # movimiento B
NARANJO = "#eb6834"  # movimiento original
CONFIGS = ["base", "P0=0.5", "P0=0.2", "alfa=0.90", "alfa=0.99", "L=0.5", "L=2"]
ETIQUETAS = ["Base", "$P_0$ 0,5", "$P_0$ 0,2", r"$\alpha$ 0,90", r"$\alpha$ 0,99", "$L$ 0,5", "$L$ 2"]


def leer(nombre):
    with open(R + nombre) as f:
        return list(csv.DictReader(f))


# (a) promedio sobre las 12 instancias del delta promedio de cada tramo
tramos = leer("vecindad_tramos.csv")
delta = {"original": [0] * 5, "B": [0] * 5}
cuantas = {"original": [0] * 5, "B": [0] * 5}
for fila in tramos:
    t = int(fila["tramo"]) - 1
    delta[fila["mov"]][t] += float(fila["delta_promedio"])
    cuantas[fila["mov"]][t] += 1
for mov in delta:
    for t in range(5):
        delta[mov][t] /= cuantas[mov][t]

# (b) promedio de % de mejora y de evaluaciones de cada configuracion con el movimiento B
param = leer("parametros.csv")
mejora = {"b": {c: [] for c in CONFIGS}, "orig": {c: [] for c in CONFIGS}}
evals = {"b": {c: [] for c in CONFIGS}, "orig": {c: [] for c in CONFIGS}}
for fila in param:
    g = int(fila["greedy"])
    mejora[fila["mov"]][fila["config"]].append(100.0 * (g - int(fila["reloc"])) / g)
    evals[fila["mov"]][fila["config"]].append(int(fila["evaluaciones"]))

plt.rcParams.update({"font.size": 8, "axes.spines.top": False, "axes.spines.right": False})
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(6.5, 3.6), gridspec_kw={"width_ratios": [1, 1.55]})

x = [1, 2, 3, 4, 5]
ax1.plot(x, delta["original"], color=NARANJO, marker="o", markersize=4, linewidth=1.5, label="A (puntual)")
ax1.plot(x, delta["B"], color=AZUL, marker="s", markersize=4, linewidth=1.5, linestyle="--", label="B (con reconstrucción)")
ax1.set_xticks(x)
ax1.set_xlabel("Tramo del turno cambiado")
ax1.set_ylabel(r"$\Delta$ promedio del vecino")
ax1.set_ylim(bottom=0)
ax1.grid(axis="y", color="#dddddd", linewidth=0.5)
ax1.legend(frameon=False)
ax1.set_title("(a) Vecindario del greedy", fontsize=8)

# barras horizontales: una fila por configuracion, original y B lado a lado,
# ordenadas por evaluaciones promedio con B (de menos a mas, de arriba hacia abajo)
ev_b = {c: sum(evals["b"][c]) / len(evals["b"][c]) for c in CONFIGS}
orden = sorted(range(len(CONFIGS)), key=lambda i: ev_b[CONFIGS[i]])
CONFIGS = [CONFIGS[i] for i in orden]
ETIQUETAS = [ETIQUETAS[i] + "\n" + f"{ev_b[CONFIGS[k]]:,.0f}".replace(",", ".") + " ev." for k, i in enumerate(orden)]
filas = list(range(len(CONFIGS)))[::-1]
alto = 0.36
for mov, color, nombre, corre in [("orig", NARANJO, "A", -alto / 2), ("b", AZUL, "B", alto / 2)]:
    ys = [sum(mejora[mov][c]) / len(mejora[mov][c]) for c in CONFIGS]
    ax2.barh([f + corre for f in filas], ys, height=alto * 0.92, color=color, label=nombre)
    for f, v in zip(filas, ys):
        ax2.text(v + 0.15, f + corre, f"{v:.1f}".replace(".", ","), va="center", fontsize=7)
ax2.set_yticks(filas)
ax2.set_yticklabels(ETIQUETAS, fontsize=7)
ax2.set_xlim(0, 15)
ax2.set_xticks([0, 2, 4, 6, 8, 10, 12])
ax2.set_xlabel("Mejora promedio sobre greedy (%)")
ax2.grid(axis="x", color="#dddddd", linewidth=0.5)
ax2.legend(frameon=False, loc="center right", fontsize=7, handles=ax2.get_legend_handles_labels()[0][::-1])
ax2.set_title("(b) Configuraciones de par\u00e1metros", fontsize=8)

fig.tight_layout(w_pad=2.5)
fig.savefig(R + "figuras.pdf")
fig.savefig(R + "figuras.png", dpi=200)
print("Figuras generadas en " + R + " (figuras.pdf y figuras.png)")
