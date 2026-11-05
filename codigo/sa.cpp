#include "crp.h"
#include <algorithm>
#include <cmath>
#include <random>

using namespace std;

// Genera un vecino de la lista: elige una posicion k al azar y le pone una pila
// al azar distinta a la que tenia. Si el cambio deja la lista invalida no pasa
// nada, decodificar lo repara con min-max.
// Movimiento original (movB = false): el resto de la lista se mantiene igual.
// Movimiento B (movB = true): se corta la lista despues de k, asi lo que viene
// despues lo decide min-max segun el patio nuevo (evita el efecto en cadena).
vector<int> vecino(const vector<int>& lista, int m, mt19937& gen, bool movB) {
    vector<int> v = lista;
    if (v.empty()) return v;
    uniform_int_distribution<int> posicion(0, v.size() - 1);
    uniform_int_distribution<int> pila(0, m - 2);  // m-1 opciones (todas menos la actual)
    int k = posicion(gen);
    int nueva = pila(gen);  
    if (nueva >= v[k]) nueva++;  // se salta la pila que ya estaba
    v[k] = nueva;
    if (movB) v.resize(k + 1);
    return v;
}

// Calcula la temperatura inicial para la instancia. Genera 100 vecinos de la
// solucion greedy, se queda con los que empeoran (delta > 0) y toma la mediana.
// T0 se elige para que ese empeoramiento tipico se acepte con probabilidad P0:
// e^(-dmed/T0) = P0  ->  T0 = -dmed / ln(P0)
double calibrarT0(const Patio& p, const vector<int>& lista, int costo, mt19937& gen, bool movB, double P0) {
    vector<int> deltas, reparada;
    vector<Movimiento> movs;
    for (int i = 0; i < 100; i++) {
        vector<int> v = vecino(lista, p.m, gen, movB);
        int d = decodificar(p, v, reparada, movs) - costo;
        if (d > 0) deltas.push_back(d);
    }
    double dmed = 1;  // si ningun vecino empeora se usa el minimo posible
    if (!deltas.empty()) {
        sort(deltas.begin(), deltas.end());
        dmed = deltas[deltas.size() / 2];
    }
    return -dmed / log(P0);
}

// Simulated Annealing sobre la lista de destinos por turno.
// Parte de la solucion greedy (min-max) y calibra T0 con calibrarT0. En cada
// temperatura hace L iteraciones (L = factorL * largo de la lista greedy), baja T = alfa*T y se para
// cuando T < Tf. Tf se fija para que al final empeorar en 1 se acepte un 1%.
// Devuelve el mejor numero de relocalizaciones y deja en mejorLista y mejorMovs
// la mejor solucion encontrada. En T0 queda la temperatura inicial usada y en evals
// cuantas soluciones se evaluaron en total (cuantas veces se llamo a decodificar).
// par.movB elige el movimiento (ver vecino).
int simulatedAnnealing(const Patio& p, const Parametros& par, vector<int>& mejorLista, vector<Movimiento>& mejorMovs, double& T0, long long& evals) {
    mt19937 gen(par.semilla);
    uniform_real_distribution<double> azar(0.0, 1.0);

    // solucion inicial: greedy
    vector<int> vacia, actual;
    vector<Movimiento> movs;
    int costoActual = decodificar(p, vacia, actual, movs);
    evals = 1;
    int mejorCosto = costoActual;
    mejorLista = actual;
    mejorMovs = movs;

    T0 = 0;
    if (actual.empty()) return 0;  // no hay relocalizaciones, el greedy ya es optimo
    int L = max(1, (int)round(par.factorL * actual.size()));  // iteraciones por temperatura

    T0 = calibrarT0(p, actual, costoActual, gen, par.movB, par.P0);
    evals += 100;  // los vecinos que usa calibrarT0
    double Tf = -1.0 / log(0.01);
    double T = T0;
    while (T > Tf) {
        for (int it = 0; it < L; it++) {
            vector<int> v = vecino(actual, p.m, gen, par.movB);
            vector<int> reparada;
            int costo = decodificar(p, v, reparada, movs);
            evals++;
            int delta = costo - costoActual;
            // si mejora o queda igual se acepta, si empeora se acepta con prob e^(-delta/T)
            if (delta <= 0 || azar(gen) < exp(-delta / T)) {
                actual = reparada;  // se guarda la lista reparada (decision 2)
                costoActual = costo;
                if (costoActual < mejorCosto) {
                    mejorCosto = costoActual;
                    mejorLista = actual;
                    mejorMovs = movs;
                }
            }
        }
        T = par.alfa * T;
    }
    return mejorCosto;
}
