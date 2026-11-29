#include <iostream>
#include "grafo.h"

using namespace std;


int main () {
    Grafo* g = new Grafo(4);

    for (int i = 2; i <= 4; i++){
        g->adicionaAresta(1, i);
    }

    g->imprimeGrafo();

    return 0;
}