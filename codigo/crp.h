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

Patio leerInstancia(const string& archivo);
void imprimirPatio(const Patio& p);
int decodificar(Patio p, vector<int>& lista);
