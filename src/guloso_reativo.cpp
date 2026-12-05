#include <iostream>
#include <algorithm>
#include <cmath>
#include <random>
#include "guloso_randomizado.h"
#include "guloso_reativo.h"

using namespace std;

GulosoReativo::GulosoReativo() {}

void GulosoReativo::atualizaProbabilidades(vector<double>& p, const vector<int>& soma, const vector<int>& quantidade, int maiorNumeroFolhas) {
    int m = p.size();
    vector<double> q(m);
    double somaQ = 0;
    for (int j = 0; j < m; j++) {
        if (quantidade[j] > 0 && maiorNumeroFolhas > 0) {
            double media = (double)soma[j] / quantidade[j];
            q[j] = media / maiorNumeroFolhas;
        } else {
            q[j] = 1;
        }

        somaQ += q[j];
    }

    for (int j = 0; j < m; j++) {
        p[j] = q[j] / somaQ;
    }
}

Grafo* GulosoReativo::geraAGMaxFolhas(Grafo* g, vector<float> alfas, int numIter, int bloco, mt19937& gerador){
    int n = g->getN();
    int m = alfas.size();   

    //de probabilidades
    vector<double> p(m, 1.0/m);
    //de soma (media)
    vector<int> soma(m, 0);
    //qtd de execuções de cada alfa (media)
    vector<int> qtd(m, 0);
    
    Grafo* melhorAG = new Grafo(n);
    int maiorNumeroFolhas = -1;

    GulosoRandomizado* randomizado = new GulosoRandomizado();
    
    for(int i=0; i<numIter; i++){
        if (i>0 && (i % bloco==0)){
            atualizaProbabilidades(p, soma, qtd, maiorNumeroFolhas);
        }
        //sorteia alfa usando p
        discrete_distribution<int> escolher(p.begin(), p.end());
        int indice = escolher(gerador);
        float alfa = alfas[indice];
        
        Grafo* AGMaxFolhas = randomizado->geraAGMaxFolhas(g, alfa, 1, gerador);
        int numeroFolhas = randomizado->verificaFolhas(AGMaxFolhas);

        soma[indice] += numeroFolhas;
        qtd[indice]++;

        if(numeroFolhas > maiorNumeroFolhas){
            delete melhorAG;
            melhorAG = AGMaxFolhas;
            maiorNumeroFolhas = numeroFolhas;
        }else{
            delete AGMaxFolhas;
        }
    }
    delete randomizado;
    return melhorAG;
}

