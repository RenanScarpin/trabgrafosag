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
Grafo* Guloso::geraAGMaxFolhas(Grafo* g) {
    // solução final: matriz com 1s apenas nos vértices incluídos na árvore

    int n = g->getN();

    Grafo* AGMaxFolhas = new Grafo(n);

    // inicia solução vazia
    vector<int> S = {};

    vector<int> restantes = this->geraLcOrdenada(n,g);

    while(!restantes.empty()){
        vector<int> LC;

        // se a solução está vazia, LC = todos os vértices
        if(S.empty()){
            LC = restantes;
          // senão, LC recebe os vértices de restante que tem aresta para os vértices na solução
        } else {
            for(int e : restantes){
                for(int v : S){
                    if(g->verificaAresta(e, v)){
                        LC.push_back(e);
                        break;
                    }
                }
            }
        }

        if(LC.empty())
            break;

        int e = LC[0];

        // percorre até achar o 1o vértice da solução que tem aresta pra e
        if(!S.empty()){
            for(int v : S){
                if(g->verificaAresta(e, v)){
                    AGMaxFolhas->adicionaAresta(e, v);
                    break;
                }
            }
        }

        S.push_back(e);

        // find retorna a posição de 'e' e retira de restantes
        restantes.erase(find(restantes.begin(), restantes.end(), e));
    }  
    return AGMaxFolhas;
}