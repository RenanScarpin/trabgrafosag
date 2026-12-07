#include "leitor.h"

#include <fstream>
#include <stdexcept>

using namespace std;

Grafo lerGrafo(const string& caminho) {
    ifstream arquivo(caminho.c_str());
    if (!arquivo) {
        throw runtime_error("Erro ao abrir arquivo.");
    }

    // lê o número de vértices e arestas e pula os nomes das colunas.
    string rotulo;
    int numeroVertices;
    int numeroArestas;
    string colunaId;
    string colunaOrigem;
    string colunaDestino;

    if (!(arquivo >> rotulo >> numeroVertices >> rotulo >> numeroArestas >>
          colunaId >> colunaOrigem >> colunaDestino) ||
        numeroVertices < 0 || numeroArestas < 0) {
        throw runtime_error("Arquivo inválido.");
    }

    Grafo grafo(numeroVertices);

    // lê o ID da aresta e os dois vértices de cada aresta
    for (int i = 0; i < numeroArestas; ++i) {
        string idAresta;
        int origem;
        int destino;

        if (!(arquivo >> idAresta >> origem >> destino) ||
            origem < 1 || origem > numeroVertices ||
            destino < 1 || destino > numeroVertices) {
            throw runtime_error("Arquivo inválido.");
        }

        // adiciona aresta no grafo
        grafo.adicionaAresta(origem, destino);
    }

    return grafo;
}
