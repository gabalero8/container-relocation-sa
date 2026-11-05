#include <cctype>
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
        cerr << "Uso: ./crp <instancia.dat> [-s semilla] [-m b|orig] [-p P0] [-a alfa] [-l factorL]" << endl;
        return 1;
    }

    // leer las flags, lo que no se ponga queda con el valor por defecto
    Parametros par;
    for (int i = 2; i < argc; i += 2) {
        string flag = argv[i];
        if (i + 1 >= argc) {
            cerr << "Falta el valor de " << flag << endl;
            return 1;
        }
        string val = argv[i + 1];
        for (char& c : val) c = tolower(c);
        if (flag == "-s") par.semilla = atoi(val.c_str());
        else if (flag == "-m" && (val == "b" || val == "orig")) par.movB = (val == "b");
        else if (flag == "-p") par.P0 = atof(val.c_str());
        else if (flag == "-a") par.alfa = atof(val.c_str());
        else if (flag == "-l") par.factorL = atof(val.c_str());
        else {
            cerr << "Flag o valor no valido: " << flag << " " << val << endl;
            return 1;
        }
    }
    // P0 y alfa tienen que estar entre 0 y 1 (sin incluirlos), si no T0 o el enfriamiento no tienen sentido
    if (par.P0 <= 0 || par.P0 >= 1 || par.alfa <= 0 || par.alfa >= 1) {
        cerr << "P0 y alfa deben estar entre 0 y 1 (sin incluir 0 ni 1)" << endl;
        return 1;
    }
    if (par.factorL <= 0) {
        cerr << "factorL debe ser mayor que 0" << endl;
        return 1;
    }

    Patio p = leerInstancia(argv[1]);
    cout << "Instancia: " << argv[1] << endl;
    cout << "m = " << p.m << ", n = " << p.n << ", h = " << p.h << ", H = " << p.H << endl;
    imprimirPatio(p);

    cout << "Movimiento: " << (par.movB ? "B" : "original") << ", semilla: " << par.semilla
         << ", P0: " << par.P0 << ", alfa: " << par.alfa << ", factorL: " << par.factorL << endl;

    // greedy: min-max (solo para mostrar con cuanto parte el SA)
    vector<int> vacia, lista;
    vector<Movimiento> movs;
    int greedy = decodificar(p, vacia, lista, movs);

    double T0;
    long long evals;
    auto inicio = chrono::steady_clock::now();
    int reloc = simulatedAnnealing(p, par, lista, movs, T0, evals);
    auto fin = chrono::steady_clock::now();
    cout << "T0: " << T0 << endl;
    cout << "Evaluaciones: " << evals << endl;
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
    f << "Movimiento: " << (par.movB ? "B" : "original") << ", semilla: " << par.semilla
      << ", P0: " << par.P0 << ", alfa: " << par.alfa << ", factorL: " << par.factorL
      << ", T0: " << T0 << ", evaluaciones: " << evals << endl;
    escribirSalida(f, greedy, reloc, ms, lista, movs);
    cout << "Salida guardada en salidas/" << nombre << ".txt" << endl;
    return 0;
}
