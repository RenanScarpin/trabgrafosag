#ifndef GULOSO_RANDOMIZADO_H
#define GULOSO_RANDOMIZADO_H

#include <vector>
#include "grafo.h"
#include "aresta.h"

class GulosoRandomizado {
    public:
        GulosoRandomizado();
        vector <int> geraLcOrdenada(int n, Grafo* g);
        Grafo* geraAGMaxFolhas(Grafo* g, float a, int numIter);
        vector<int> verificaFolhas(Grafo* AGMaxFolhas);
};

#endif