#include <chrono>
#include <fstream>
#include <iostream>
#include <vector>
#include "crp.h"

using namespace std;

// Funcion que escribe la solucion en un archivo de salida o por pantalla segun como se llame.
void escribirSalida(ostream& out, int reloc, double ms, const vector<int>& lista, const vector<Movimiento>& movs) {
    out << "Relocalizaciones: " << reloc << endl;
    out << "Tiempo: " << ms << " ms" << endl;
    out << "Lista:";
    for (int d : lista) out << " S" << d + 1;
    out << endl;
    out << "Movimientos (bloque origen destino):" << endl;
    for (Movimiento mv : movs)
        out << mv.bloque << " S" << mv.origen + 1 << " S" << mv.destino + 1 << endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Se debe ingresar: ./crp <instancia.dat en cuestión>" << endl;
        return 1;
    }

    Patio p = leerInstancia(argv[1]);
    cout << "Instancia: " << argv[1] << endl;
    cout << "m = " << p.m << ", n = " << p.n << ", h = " << p.h << ", H = " << p.H << endl;
    imprimirPatio(p);

    // greedy: min-max
    vector<int> vacia, lista;
    vector<Movimiento> movs;
    auto inicio = chrono::steady_clock::now();
    int reloc = decodificar(p, vacia, lista, movs);
    auto fin = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(fin - inicio).count();

    escribirSalida(cout, reloc, ms, lista, movs);  // pantalla

    // archivo: salidas/<nombre de la instancia>.txt
    string nombre = argv[1];
    nombre = nombre.substr(nombre.find_last_of('/') + 1);  // saca la carpeta
    nombre = nombre.substr(0, nombre.find_last_of('.'));   // saca el .dat
    ofstream f("salidas/" + nombre + ".txt");
    if (!f) {
        cerr << "No se pudo crear salidas/" << nombre << ".txt (correr desde la carpeta codigo/)" << endl;
        return 1;
    }
    f << "Instancia: " << nombre << endl;
    escribirSalida(f, reloc, ms, lista, movs);
    cout << "Salida guardada en salidas/" << nombre << ".txt" << endl;
    return 0;
}
