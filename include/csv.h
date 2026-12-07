#ifndef CSV_H
#define CSV_H
#include <string>
using namespace std;

void registraResultado(const string& instancia, int vertices, int arestas, const string& algoritmo, const string& alfa, int iteracoes, int bloco, unsigned seed, double tempoMs, int melhorSolucao,double mediaFolhas = -1, double melhorAlfa = -1);

#endif