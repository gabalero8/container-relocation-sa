#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>
#include "crp.h"

using namespace std;

// Funcion que escribe la solucion en un archivo de salida o por pantalla segun como se llame.
void escribirSalida(ostream& out, int greedy, int reloc, double ms, const vector<int>& lista, const vector<Movimiento>& movs) {
    out << "Greedy (solucion inicial): " << greedy << endl;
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
        cerr << "Se debe ingresar: ./crp <instancia.dat en cuestión> [semilla]" << endl;
        return 1;
    }

    Patio p = leerInstancia(argv[1]);
    cout << "Instancia: " << argv[1] << endl;
    cout << "m = " << p.m << ", n = " << p.n << ", h = " << p.h << ", H = " << p.H << endl;
    imprimirPatio(p);

    unsigned semilla = 1;
    if (argc >= 3) semilla = atoi(argv[2]);
    cout << "Semilla: " << semilla << endl;

    // greedy: min-max (solo para mostrar con cuanto parte el SA)
    vector<int> vacia, lista;
    vector<Movimiento> movs;
    int greedy = decodificar(p, vacia, lista, movs);

    // SA (el T0 lo calcula el mismo SA segun la instancia)
    double T0;
    auto inicio = chrono::steady_clock::now();
    int reloc = simulatedAnnealing(p, semilla, lista, movs, T0);
    auto fin = chrono::steady_clock::now();
    cout << "T0: " << T0 << endl;
    double ms = chrono::duration<double, milli>(fin - inicio).count();

    escribirSalida(cout, greedy, reloc, ms, lista, movs);  // pantalla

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
    escribirSalida(f, greedy, reloc, ms, lista, movs);
    cout << "Salida guardada en salidas/" << nombre << ".txt" << endl;
    return 0;
}
