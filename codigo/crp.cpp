#include "crp.h"
#include <cstdlib>
#include <fstream>
#include <iostream>

using namespace std;

// Funcion para leer las instancias de cada archivo.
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

// Funcion para imprimir el patio.
void imprimirPatio(const Patio& p) {
    for (int i = 0; i < p.m; i++) {
        cout << "S" << i + 1 << ":";
        for (int b : p.pilas[i]) cout << " " << b;
        cout << endl;
    }
}

// Funcion auxiliar que devuelve el minimo de la pila i del patio p.
int minimoPila(const Patio& p, int i) {
    int mn = p.n + 1;
    for (int b : p.pilas[i]) {
        if (b < mn) mn = b;
    }
    return mn;
}

// Regla min-max (Caserta 2012): elige la pila destino para el bloque c que
// esta en la cima de la pila origen. Si hay pilas que su minimo es mayor que c
// se elige la de menor minimo. Si no la de mayor minimo. Empate por menor indice.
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
// La k-esima relocalizacion va a la pila entrada[k] si existe y es valida
// (no es la pila origen y no esta llena). Si no la decide min-max.
// En salida queda lo que realmente paso (la lista reparada) y en movs cada
// movimiento completo.
int decodificar(Patio p, const vector<int>& entrada, vector<int>& salida, vector<Movimiento>& movs) {
    salida.clear();
    movs.clear();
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
            int destino;
            if (reloc < (int)entrada.size() && entrada[reloc] != origen &&
                (int)p.pilas[entrada[reloc]].size() < p.H) {
                destino = entrada[reloc];
            } else {
                destino = minMax(p, origen, b);
            }
            p.pilas[origen].pop_back();
            p.pilas[destino].push_back(b);
            salida.push_back(destino);
            movs.push_back({b, origen, destino});
            reloc++;
        }
        p.pilas[origen].pop_back();  // retirar c
    }
    return reloc;
}


