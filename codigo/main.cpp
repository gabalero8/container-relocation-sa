#include <iostream>
#include <vector>
#include "crp.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Se debe ingresar: ./crp <instancia.dat en cuestión>" << endl;
        return 1;
    }

    Patio p = leerInstancia(argv[1]);
    cout << "Instancia: " << argv[1] << endl;
    cout << "m = " << p.m << ", n = " << p.n << ", h = " << p.h << ", H = " << p.H << endl;
    imprimirPatio(p);

    vector<int> lista;
    int reloc = decodificar(p, lista);
    cout << "Relocalizaciones (greedy): " << reloc << endl;
    cout << "Lista:";
    for (int d : lista) cout << " S" << d + 1;
    cout << endl;
    return 0;
}
