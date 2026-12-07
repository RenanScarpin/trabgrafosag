#ifndef SAIDA_H
#define SAIDA_H

#include <string>
#include "grafo.h"

using namespace std;

void salvaGrafos(Grafo& grafoUsado, Grafo& resultadoGuloso,
                 Grafo& resultadoRandomizado, Grafo& resultadoReativo,
                 const string& caminho);

#endif