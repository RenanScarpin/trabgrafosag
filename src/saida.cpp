#include "saida.h"

#include <fstream>
#include <stdexcept>

using namespace std;

void salvaGrafos(Grafo& grafoUsado, Grafo& resultadoGuloso, Grafo& resultadoRandomizado, Grafo& resultadoReativo, const string& caminho) {

    ofstream arquivo(caminho.c_str());
    if (!arquivo) {
        throw runtime_error("Erro ao criar arquivo de saida.");
    }

    arquivo << "Grafo usado\n";
    grafoUsado.imprimeGrafo(arquivo);

    arquivo << "\nResultado guloso\n";
    resultadoGuloso.imprimeGrafo(arquivo);

    arquivo << "\nResultado guloso randomizado\n";
    resultadoRandomizado.imprimeGrafo(arquivo);
    
    arquivo << "\nResultado guloso reativo\n";
    resultadoReativo.imprimeGrafo(arquivo);

    if (!arquivo) {
        throw runtime_error("Erro ao gravar arquivo de saida.");
    }
}