#include <iostream>
#include "grafo.h"
#include "leitor.h"
#include "guloso.h"
#include "guloso_randomizado.h"
#include "guloso_reativo.h"
#include "saida.h"
#include <random>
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

int main (int argc, char* argv[]) {
    // verifica se a seed foi passada como argumento, se sim, converte em unsigned
    // se não, gera aleatoriamente
    unsigned seed = argc > 1 ? static_cast<unsigned>(stoul(argv[1])) : random_device{}();
    
    cout << "Seed usada: " << seed << "\n";
    mt19937 generator(seed);
    Grafo g = lerGrafo("instancias/V0030_d10.txt");

    imprimeResumo("Grafo carregado", &g);

    //guloso normal
    Guloso* guloso = new Guloso();
    Grafo* g2 = guloso->geraAGMaxFolhas(&g);
    imprimeResumo("Guloso", g2);

    //guloso randomizado
    GulosoRandomizado* guloso_randomizado = new GulosoRandomizado();
    Grafo*  g3 = guloso_randomizado->geraAGMaxFolhas(&g,0.5,5,generator);
    imprimeResumo("Resultado randomizado", g3);

    //guloso reativo
    GulosoReativo* guloso_reativo = new GulosoReativo();
    vector<float> a = {0.2, 0.3, 0.4};
    Grafo* g4 = guloso_reativo->geraAGMaxFolhas(&g,a,100,10,generator);
    imprimeResumo("Resultado reativo", g4);

    salvaGrafos(g, *g2, *g3, *g4, "saida.txt");

    return 0;
}