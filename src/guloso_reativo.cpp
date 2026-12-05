#include <iostream>
#include <algorithm>
#include <cmath>
#include <random>
#include "guloso_randomizado.h"

using namespace std;

GulosoReativo::GulosoReativo() {}

int GulosoReativo::verificaFolhas(Grafo* AGMaxFolhas){

}


Grafo* GulosoReativo::geraAGMaxFolhas(Grafo* g, vector<float> a, int numIter, mt19937& generator, int bloco) {
    int n = g->getN();

    int m = a.size();
    //de probabilidades
    vector<double> p(m, 1.0/m);
    //de soma (media)
    vector<int> soma(m, 0);
    //qtd de execuções de cada alfa (media)
    vector<int> qtd(m, 0);
    
    Grafo* melhorAG = new Grafo(n);
    vector<int> maiorNumeroFolhas = -1;

    GulosoRandomizado* randomizado = new GulosoRandomizado();

    //vetor media
    for(int i=0; i<numIter; i++){
        
    }

    delete randomizado;
}

