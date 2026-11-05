#pragma once
#include <string>
#include <vector>

using namespace std;

struct Patio {
    int m;  // numero de pilas
    int n;  // numero de bloques
    int h;  // altura inicial de las pilas
    int H;  // altura maxima (h + 2, segun el instructivo)
    vector<vector<int>> pilas;
};

// Un movimiento: el bloque, la pila de la que sale y la pila a la que llega.
struct Movimiento {
    int bloque, origen, destino;
};

Patio leerInstancia(const string& archivo);
void imprimirPatio(const Patio& p);
int decodificar(Patio p, const vector<int>& entrada, vector<int>& salida, vector<Movimiento>& movs);

// Parametros del SA (se leen de la linea de comandos, ver README).
struct Parametros {
    unsigned semilla = 1;  // semilla del generador aleatorio
    bool movB = true;      // true = movimiento B, false = movimiento original
    double P0 = 0.8;       // prob. de aceptar el empeoramiento tipico al inicio (para T0)
    double alfa = 0.95;    // factor de enfriamiento, T = alfa * T
    double factorL = 1.0;  // iteraciones por temperatura = factorL * largo de la lista greedy
};

// sa.cpp
int simulatedAnnealing(const Patio& p, const Parametros& par, vector<int>& mejorLista, vector<Movimiento>& mejorMovs, double& T0, long long& evals);
