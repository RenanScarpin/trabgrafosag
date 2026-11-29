#ifndef GULOSO_H
#define GULOSO_H

#include <vector>
#include "grafo.h"
#include "aresta.h"

class Guloso {
    public:
        Guloso();
        vector <int> geraLcOrdenada(int n);
        void atualizaLC();
        void verificaCiclo();
        Grafo* geraAGMaxFolhas(Grafo g);
};

#endif