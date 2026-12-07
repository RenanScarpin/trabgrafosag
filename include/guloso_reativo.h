#ifndef GULOSO_REATIVO_H
#define GULOSO_REATIVO_H

#include <vector>
#include <random>
#include "grafo.h"
#include "aresta.h"

class GulosoReativo {
    private:
        void atualizaProbabilidades(std::vector<double>& p, const std::vector<int>& soma, const std::vector<int>& quantidade, int maiorNumeroFolhas);
    public:
        GulosoReativo();
        Grafo* geraAGMaxFolhas(Grafo* g, vector<float> a, int numIter, int bloco,mt19937& gerador, double* mediaFolhas = 0, float* melhorAlfa = 0);
};

#endif