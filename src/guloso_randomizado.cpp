#include <iostream>
#include <algorithm>
#include <cmath>
#include <random>
#include "guloso_randomizado.h"

using namespace std;

GulosoRandomizado::GulosoRandomizado() {}

int GulosoRandomizado::verificaFolhas(Grafo* AGMaxFolhas){
    int folhas = 0;

    for(int i = 0; i<AGMaxFolhas->getN(); i++){
        int cont = 0; 
        for(int j = 0; j<AGMaxFolhas->getN(); j++){
            if(AGMaxFolhas->getMatriz()[i][j] == 1)
                cont++;
        }
        if(cont==1)
            folhas++;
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
    random_device rd;
    mt19937 gerador(rd());

    int n = g->getN();

    Grafo* melhorAG = new Grafo(n);
    int maiorNumeroFolhas = -1;

    for(int i = 1; i<=numIter; i++){
        Grafo* AGMaxFolhas = new Grafo(n);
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

            // define um sorteio entre 0 e k - 1
            uniform_int_distribution<int> escolher(0, k - 1);
            int e = LC[escolher(gerador)];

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
        
        int numeroFolhas = verificaFolhas(AGMaxFolhas);

        if (numeroFolhas > maiorNumeroFolhas) {
            delete melhorAG;
            melhorAG = AGMaxFolhas;
            maiorNumeroFolhas = numeroFolhas;
        } else {
            delete AGMaxFolhas;
        }
    }
    
    return melhorAG;
}