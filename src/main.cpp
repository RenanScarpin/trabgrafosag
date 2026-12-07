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

void imprimeResumo(const string& nome, Grafo* grafo) {
    int somaGraus = 0;
    int folhas = 0;

    for (int vertice = 1; vertice <= grafo->getN(); vertice++) {
        int grau = grafo->retornaGrau(vertice);
        somaGraus += grau;
        if (grau == 1) {
            folhas++;
        }
    }

    cout << nome << "\n";
    cout << "Numero de vertices: " << grafo->getN() << "\n";
    cout << "Numero de arestas: " << somaGraus / 2 << "\n";
    cout << "Numero de folhas: " << folhas << "\n\n";
}

int main () {
    Grafo g = lerGrafo("instancias/V0030_d10.txt");

    imprimeResumo("Grafo carregado", &g);

    //guloso normal
    Guloso* guloso = new Guloso();
    Grafo* g2 = guloso->geraAGMaxFolhas(&g);
    imprimeResumo("Guloso", g2);

    //escolha da seed
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    mt19937 generator(seed);

    //guloso randomizado
    GulosoRandomizado* guloso_randomizado = new GulosoRandomizado();
    Grafo*  g3 = guloso_randomizado->geraAGMaxFolhas(&g,0.5,5,generator);
    imprimeResumo("Resultado randomizado", g3);

    //guloso reativo
    GulosoReativo* guloso_reativo = new GulosoReativo();
    vector<float> a = {0.2, 0.3, 0.4};
    Grafo* g4 = guloso_reativo->geraAGMaxFolhas(&g,a,100,10,generator);
    imprimeResumo("Resultado reativo", g4);

    return 0;
}