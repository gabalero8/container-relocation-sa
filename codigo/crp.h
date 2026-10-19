#pragma once
#include <string>
#include <vector>

struct Patio {
    int m;  // numero de pilas
    int n;  // numero de bloques
    int h;  // altura inicial de las pilas
    int H;  // altura maxima (h + 2, segun el instructivo)
    std::vector<std::vector<int>> pilas;
};

Patio leerInstancia(const std::string& archivo);
void imprimirPatio(const Patio& p);
