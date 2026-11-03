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

// sa.cpp
int simulatedAnnealing(const Patio& p, unsigned semilla, vector<int>& mejorLista, vector<Movimiento>& mejorMovs, double& T0);
