#include <iostream>
#include <algorithm>
#include <cmath>
#include "guloso_randomizado.h"

using namespace std;

GulosoRandomizado::GulosoRandomizado() {}

vector<int> verificaFolhas(Grafo* AGMaxFolhas){
    vector<int> folhas = {};
    for(int i = 0; i<AGMaxFolhas->getN(); i++){
        int cont = 0; 
        for(int j = 0; j<AGMaxFolhas->getN(); j++){
            if(AGMaxFolhas->getMatriz()[i][j] == 1)
                cont++;
        }
        if(cont==1)
            folhas.push_back(i+1);
    }
    return folhas;
}

// gera e ordena LC crescente
vector<int> GulosoRandomizado::geraLcOrdenada(int n, Grafo* g) {
    vector<int> LC;

    for (int i = 0; i < n; i++) {
        LC.push_back(i + 1);
    }

    sort(LC.begin(), LC.end(), [g](int a, int b) {
        return g->retornaGrau(a) > g->retornaGrau(b);
    });
    
    return LC;
}

Grafo* GulosoRandomizado::geraAGMaxFolhas(Grafo* g, float a, int numIter) {

    int n = g->getN();

    Grafo* AGMaxFolhas = new Grafo(n);

    // inicia solução vazia com vértices
    vector<int> S = {};

    for(int i = 1; i<=numIter; i++){
        vector<int> W = {};
        vector<int> LC = this->geraLcOrdenada(n,g);
        while (!LC.empty()){
            int k = max(1,int(ceil(a*LC.size())));
            int e = LC[k];
            for(int j = 0; j<W.size(); j++){
                if(g->verificaAresta(e, W[j])){
                    AGMaxFolhas->adicionaAresta(e, W[j]);
                    LC.erase(LC.begin()+k);
                    break;
                }
            }
            W = verificaFolhas(AGMaxFolhas);
            if(W.size()>S.size())
                S = W;
        }
    }
    
    return AGMaxFolhas;
}