#ifndef GRAFO_H
#define GRAFO_H

#include <vector>
#include "no.h"

using namespace std;

class Grafo {
    private:
        int n;
        vector<No> nos;
        vector<vector<int>> matriz;
    
    public:
        Grafo(int n);
        
        void inicializaMatriz();

        void adicionaAresta(int v, int u);

        void imprimeGrafo();
};

#endif