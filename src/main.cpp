#include <iostream>
#include "grafo.h"
#include "leitor.h"
#include "guloso.h"
#include "guloso_randomizado.h"
#include "guloso_reativo.h"
#include "saida.h"
#include "csv.h"
#include "verificador.h"
#include <chrono>
#include <random>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>

using namespace std;

int contaArestas(Grafo* grafo) {
    int somaGraus = 0;
    for (int vertice = 1; vertice <= grafo->getN(); vertice++) {
        somaGraus += grafo->retornaGrau(vertice);
    }
    return somaGraus / 2;
}

int contaFolhas(Grafo* grafo) {
    int folhas = 0;
    for (int vertice = 1; vertice <= grafo->getN(); vertice++) {
        if (grafo->retornaGrau(vertice) == 1) {
            folhas++;
        }
    }
    return folhas;
}

void imprimeResumo(const string& nome, Grafo* grafo) {
    cout << nome << "\n";
    cout << "Numero de vertices: " << grafo->getN() << "\n";
    cout << "Numero de arestas: " << contaArestas(grafo) << "\n";
    cout << "Numero de folhas: " << contaFolhas(grafo) << "\n\n";
}

int verificaSolucaoOuFalha(const string& nome, Grafo* grafo, Grafo* solucao, int valorReportado) {
    const ResultadoVerificacao resultado = verificaSolucao(grafo, solucao, valorReportado);

    if (!resultado.viavel || !resultado.verificaObjetivo) {
        throw runtime_error("Verificacao falhou: " + nome);
    }

    cout << "Verificacao " << nome << ": OK\n";
    return resultado.valorObjetivo;
}

int main (int argc, char* argv[]) {
    // verifica se a seed foi passada como argumento, se sim, converte em unsigned
    // se não, gera aleatoriamente
    unsigned seed = argc > 1 ? static_cast<unsigned>(stoul(argv[1])) : random_device{}();
    
    cout << "Seed usada: " << seed << "\n";
    mt19937 generator(seed);

    const string instancia = "instancias/V0030_d10.txt";
    Grafo g = lerGrafo(instancia);
    int arestasInstancia = contaArestas(&g);

    imprimeResumo("Grafo carregado", &g);

    //guloso normal
    Guloso* guloso = new Guloso();
    chrono::steady_clock::time_point inicio = chrono::steady_clock::now();

    Grafo* g2 = guloso->geraAGMaxFolhas(&g);
    double tempoGuloso = chrono::duration<double, milli>(chrono::steady_clock::now() - inicio).count();
   
    const int folhasGuloso = verificaSolucaoOuFalha(
        "Guloso", &g, g2, contaFolhas(g2));
    imprimeResumo("Guloso", g2);
    registraResultado(instancia, g.getN(), arestasInstancia, "Guloso", "", -1, -1, seed, tempoGuloso, folhasGuloso);

    //guloso randomizado
    GulosoRandomizado* guloso_randomizado = new GulosoRandomizado();

    const float alfaRandomizado = 0.5;
    const int iteracoesRandomizado = 5;
    double mediaRandomizado = 0;

    inicio = chrono::steady_clock::now();
    
    Grafo* g3 = guloso_randomizado->geraAGMaxFolhas(&g, alfaRandomizado, iteracoesRandomizado, generator, &mediaRandomizado);

    double tempoRandomizado = chrono::duration<double, milli>(chrono::steady_clock::now() - inicio).count();
    
    const int folhasRandomizado = verificaSolucaoOuFalha(
        "Guloso randomizado", &g, g3, contaFolhas(g3));
    imprimeResumo("Resultado randomizado", g3);
    registraResultado(instancia, g.getN(), arestasInstancia, "Guloso randomizado", to_string(alfaRandomizado), iteracoesRandomizado, -1, seed, tempoRandomizado, folhasRandomizado, mediaRandomizado);

    //guloso reativo
    GulosoReativo* guloso_reativo = new GulosoReativo();

    vector<float> a = {0.2, 0.3, 0.4};
    const int iteracoesReativas = 100;
    const int tamanhoBloco = 10;
    double mediaReativa = 0;
    float melhorAlfa = 0;

    inicio = chrono::steady_clock::now();
    Grafo* g4 = guloso_reativo->geraAGMaxFolhas(&g, a, iteracoesReativas, tamanhoBloco, generator, &mediaReativa, &melhorAlfa);
    
    double tempoReativo = chrono::duration<double, milli>(chrono::steady_clock::now() - inicio).count();
    
    const int folhasReativo = verificaSolucaoOuFalha(
        "Guloso reativo", &g, g4, contaFolhas(g4));
    imprimeResumo("Resultado reativo", g4);

    ostringstream alfasReativos;
    for (size_t i = 0; i < a.size(); i++) {
        if (i > 0) alfasReativos << ';';
        alfasReativos << a[i];
    }
    
    registraResultado(instancia, g.getN(), arestasInstancia, "Guloso reativo", alfasReativos.str(), iteracoesReativas, tamanhoBloco, seed, tempoReativo, folhasReativo, mediaReativa, melhorAlfa);

    salvaGrafos(g, *g2, *g3, *g4, "saida.txt");

    return 0;
}