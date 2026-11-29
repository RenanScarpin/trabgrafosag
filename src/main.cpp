#include <iostream>
#include "grafo.h"
#include "guloso.h"
using namespace std;


int main () {
    Grafo* g = new Grafo(7);

    g->adicionaAresta(1,2);
    g->adicionaAresta(1,3);
    g->adicionaAresta(2,4);
    g->adicionaAresta(2,3);
    g->adicionaAresta(4,6);
    g->adicionaAresta(3,5);
    g->adicionaAresta(3,6);
    g->adicionaAresta(4,5);
    g->adicionaAresta(5,6);
    g->adicionaAresta(7,6);

    //g->imprimeGrafo();
    Guloso* guloso = new Guloso();
    Grafo* g2 = guloso->geraAGMaxFolhas(g);
    g2->imprimeGrafo();
    return 0;
}