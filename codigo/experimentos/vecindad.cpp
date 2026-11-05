// Programa de medicion (no es parte del SA): toma la solucion greedy de una
// instancia, genera TODOS sus vecinos (cada turno k con cada pila distinta a la
// actual) con los dos movimientos y mide cuanto cambia el costo (delta).
// Sirve para ver como es el vecindario de cada movimiento (experimentos E1 y E3).
//
// Uso: ./experimentos/vecindad <instancia.dat> tramos|empeoran
//   tramos:   por cada quinto de la lista (segun la posicion k cambiada) cuantos
//             vecinos mejoran, empatan o empeoran y el delta promedio.
//   empeoran: de los vecinos que empeoran, cuantos lo hacen en +1, +2, ...
// La salida es CSV (sin encabezado, lo pone correr.sh).
#include "../crp.h"
#include <iostream>
#include <map>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "Uso: ./experimentos/vecindad <instancia.dat> tramos|empeoran" << endl;
        return 1;
    }
    string modo = argv[2];
    if (modo != "tramos" && modo != "empeoran") {
        cerr << "El modo debe ser tramos o empeoran" << endl;
        return 1;
    }
    Patio p = leerInstancia(argv[1]);
    string nombre = argv[1];
    nombre = nombre.substr(nombre.find_last_of('/') + 1);
    nombre = nombre.substr(0, nombre.find_last_of('.'));

    // solucion greedy
    vector<int> vacia, g;
    vector<Movimiento> movs;
    int costoGreedy = decodificar(p, vacia, g, movs);
    int L = g.size();
    if (L == 0) return 0;  // sin relocalizaciones no hay vecinos

    for (int movB = 0; movB <= 1; movB++) {
        string mov = movB ? "B" : "original";
        map<int, int> empeoran;  // delta -> cantidad de vecinos

        for (int q = 0; q < 5; q++) {
            int desde = q * L / 5, hasta = (q + 1) * L / 5;  // posiciones [desde, hasta)
            int total = 0, mejora = 0, igual = 0, peor = 0;
            long long suma = 0;
            for (int k = desde; k < hasta; k++) {
                for (int d = 0; d < p.m; d++) {
                    if (d == g[k]) continue;  // tiene que ser otra pila
                    vector<int> v = g;
                    v[k] = d;
                    if (movB) v.resize(k + 1);  // igual que en vecino() de sa.cpp
                    vector<int> reparada;
                    int delta = decodificar(p, v, reparada, movs) - costoGreedy;
                    total++;
                    suma += delta;
                    if (delta < 0) mejora++;
                    else if (delta == 0) igual++;
                    else {
                        peor++;
                        empeoran[delta]++;
                    }
                }
            }
            if (modo == "tramos" && total > 0) {
                // instancia,greedy,mov,tramo,desde,hasta,vecinos,mejoran,empatan,empeoran,delta_promedio
                cout << nombre << "," << costoGreedy << "," << mov << "," << q + 1 << "," << desde + 1 << "," << hasta << ","
                     << total << "," << mejora << "," << igual << "," << peor << "," << (double)suma / total << endl;
            }
        }
        if (modo == "empeoran") {
            // instancia,mov,delta,cantidad
            for (auto& par : empeoran) cout << nombre << "," << mov << "," << par.first << "," << par.second << endl;
        }
    }
    return 0;
}
