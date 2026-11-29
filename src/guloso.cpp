#include <iostream>
#include <algorithm>
#include "guloso.h"

using namespace std;

Guloso::Guloso() {}

// gera e ordena LC crescente
vector<int> Guloso::geraLcOrdenada(int n) {
    vector<int> LC;

    for (int i = 0; i < n; i++) {
        LC[i] = i + 1;
    }

    sort(LC.begin(), LC.end());
    
    return LC;
}

// remove vértice já adicionado a solução
void Guloso::atualizaLC() {

}

// verifica se forma ciclo
void Guloso::verificaCiclo() {

}

Grafo* Guloso::geraAGMaxFolhas(Grafo g) {
    // solução final: matriz com 1s apenas nos vértices incluídos na árvore
    int n = g.getN();

    Grafo* AGMaxFolhas = new Grafo(n);

    // inicia solução vazia com vértices
    vector<int> S = {};
    
    // gera lista ordenada (crescente) de candidatos
    vector<int> LC = this->geraLcOrdenada(n);

    return AGMaxFolhas;
}