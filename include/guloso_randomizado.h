#ifndef GULOSO_RANDOMIZADO_H
#define GULOSO_RANDOMIZADO_H

#include <vector>
#include <random>
#include "grafo.h"
#include "aresta.h"

class GulosoRandomizado {
    public:
        GulosoRandomizado();
        vector <int> geraLcOrdenada(int n, Grafo* g);
        Grafo* geraAGMaxFolhas(Grafo* g, float a, int numIter, mt19937& generator,double* mediaFolhas = 0);
        int verificaFolhas(Grafo* AGMaxFolhas);
};

#endif