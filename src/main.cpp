#include <iostream>
#include "grafo.h"
#include "leitor.h"
#include "guloso.h"
#include "guloso_randomizado.h"
#include "guloso_reativo.h"
#include <random>
#include <chrono>
#include <vector>

using namespace std;

int main () {
    Grafo g = lerGrafo("instancias/V0030_d10.txt");

    // imprime o grafo carregado do arquivo
    g.imprimeGrafo();

    //guloso normal
    Guloso* guloso = new Guloso();
    Grafo* g2 = guloso->geraAGMaxFolhas(&g);
    g2->imprimeGrafo();

    //escolha da seed
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    mt19937 generator(seed);

    //guloso randomizado
    cout << "\nGuloso Randomizado"<< endl;
    GulosoRandomizado* guloso_randomizado = new GulosoRandomizado();
    Grafo*  g3 = guloso_randomizado->geraAGMaxFolhas(&g,0.5,5,generator);
    g3->imprimeGrafo();

    //guloso reativo
    cout << "\nGuloso Reativo"<< endl;
    GulosoReativo* guloso_reativo = new GulosoReativo();
    vector<float> a = {0.2, 0.3, 0.4};
    Grafo* g4 = guloso_reativo->geraAGMaxFolhas(&g,a,100,10,generator);
    g4->imprimeGrafo();

    return 0;
}