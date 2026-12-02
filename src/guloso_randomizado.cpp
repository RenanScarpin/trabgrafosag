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

    vector<int> S = {};

    for(int i = 1; i<=numIter; i++){
        vector<int> W = {};
        vector<int> restantes = this->geraLcOrdenada(n,g);
        
        while (!restantes.empty()){
            vector<int> LC;
            if(W.empty()){
                LC = restantes;
            } else {
                for(int e : restantes){
                    for(int v : W){
                        if(g->verificaAresta(e, v)){
                            LC.push_back(e);
                            break;
                        }
                    }
                }
            }

            if(LC.empty())
                break;

            int k = max(1, int(ceil(a * LC.size())));

            // verifica se k não ultrapassa o valor da LC
            k = min(k, int(LC.size()));

            int inicio = k - 1;
            int e = LC[inicio];

            if(W.empty()){
                W.push_back(e);
            } else {
                for(int v : W){
                    if(g->verificaAresta(e, v)){
                        AGMaxFolhas->adicionaAresta(e, v);
                        break;
                    }
                }
                W.push_back(e);
            }

            restantes.erase(find(restantes.begin(), restantes.end(), e));
        }
        
        W = verificaFolhas(AGMaxFolhas);
        if(W.size()>S.size())
            S = W;
    }
    
    return AGMaxFolhas;
}