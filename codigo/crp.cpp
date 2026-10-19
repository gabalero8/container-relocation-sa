#include "crp.h"
#include <cstdlib>
#include <fstream>
#include <iostream>

using namespace std;

// linea 1: m n
Patio leerInstancia(const string& archivo) {
    ifstream f(archivo);
    if (!f) {
        cerr << "Error al abrir archivo " << archivo << endl;
        exit(1);
    }

    Patio p;
    f >> p.m >> p.n;
    p.pilas.resize(p.m);

    for (int i = 0; i < p.m; i++) {
        int hi;
        f >> hi;
        for (int j = 0; j < hi; j++) {
            int b;
            f >> b;
            p.pilas[i].push_back(b);
        }
    }

    p.h = p.pilas[0].size();
    p.H = p.h + 2;
    return p;
}

void imprimirPatio(const Patio& p) {
    for (int i = 0; i < p.m; i++) {
        cout << "S" << i + 1 << ":";
        for (int b : p.pilas[i]) cout << " " << b;
        cout << endl;
    }
}
