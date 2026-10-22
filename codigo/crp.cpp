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

int minimoPila(const Patio& p, int i) {
    int mn = p.n + 1;
    for (int b : p.pilas[i]) {
        if (b < mn) mn = b;
    }
    return mn;
}

// Regla min-max (Caserta 2012): elige la pila destino para el bloque c que
// esta en la cima de la pila origen. Si hay pilas cuyo minimo es mayor que c,
// se elige la de menor minimo. Si no, la de mayor minimo. Empate: menor indice.
int minMax(const Patio& p, int origen, int c) {
    int mejorBuena = -1, minBuena = 0;
    int mejorMala = -1, minMala = 0;
    for (int i = 0; i < p.m; i++) {
        if (i == origen || (int)p.pilas[i].size() >= p.H) continue;
        int mn = minimoPila(p, i);
        if (mn > c) {
            if (mejorBuena == -1 || mn < minBuena) {
                mejorBuena = i;
                minBuena = mn;
            }
        } else {
            if (mejorMala == -1 || mn > minMala) {
                mejorMala = i;
                minMala = mn;
            }
        }
    }
    if (mejorBuena != -1) return mejorBuena;
    return mejorMala;
}

// Simula el retiro de los bloques 1..n y devuelve el numero de relocalizaciones.
// Por ahora todas las decisiones las toma min-max. En lista queda la pila
// destino de cada relocalizacion, en orden.
int decodificar(Patio p, vector<int>& lista) {
    lista.clear();
    int reloc = 0;
    for (int c = 1; c <= p.n; c++) {
        // buscar en que pila esta c
        int origen = -1;
        for (int i = 0; i < p.m; i++) {
            for (int b : p.pilas[i]) {
                if (b == c) origen = i;
            }
        }
        // mover los bloques que estan encima de c
        while (p.pilas[origen].back() != c) {
            int b = p.pilas[origen].back();
            int destino = minMax(p, origen, b);
            p.pilas[origen].pop_back();
            p.pilas[destino].push_back(b);
            lista.push_back(destino);
            reloc++;
        }
        p.pilas[origen].pop_back();  // retirar c
    }
    return reloc;
}
