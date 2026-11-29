#include <iostream>
#include <algorithm>
#include "guloso.h"

using namespace std;

Guloso::Guloso() {}

// gera e ordena LC crescente
vector<int> Guloso::geraLcOrdenada(int n, Grafo* g) {
    vector<int> LC;

    for (int i = 0; i < n; i++) {
        LC.push_back(i + 1);
    }

    sort(LC.begin(), LC.end(), [g](int a, int b) {
        return g->retornaGrau(a) > g->retornaGrau(b);
    });
    
    return LC;
}

// verifica se forma ciclo
void Guloso::verificaCiclo() {

}

Grafo* Guloso::geraAGMaxFolhas(Grafo* g) {

    // solução final: matriz com 1s apenas nos vértices incluídos na árvore
    int n = g->getN();

    Grafo* AGMaxFolhas = new Grafo(n);

    // inicia solução vazia com vértices
    vector<int> S = {};

    // gera lista ordenada (crescente) de candidatos
    vector<int> LC = this->geraLcOrdenada(n,g);

    int i = 0;

    while (!LC.empty()){
        if(S.empty()){
            cout<<LC[i];
            S.push_back(LC[i]);
            LC.erase(LC.begin());
            i++;
            continue;
        }

        int k;
        bool adicionou = false;

        for(k = 0; k<LC.size(); k++){
            for(int j = 0; j< S.size(); j++){
                if(g->verificaAresta(LC[k], S[j])){
                    AGMaxFolhas->adicionaAresta(LC[k], S[j]);
                    S.push_back(LC[k]);
                    LC.erase(LC.begin() + k);
                    adicionou = true;
                    break;
                }
            }
            if(adicionou){
                break;
            }
        }
        i++;
    }  
    return AGMaxFolhas;
}