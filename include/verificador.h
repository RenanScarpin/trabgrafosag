#ifndef VERIFICADOR_H
#define VERIFICADOR_H

#include <iosfwd>

using namespace std;

#include "grafo.h"

struct ResultadoVerificacao {
    bool viavel;
    bool verificaObjetivo;
    int valorObjetivo;
};

ResultadoVerificacao verificaSolucao(Grafo* grafo, Grafo* solucao, int valorObjetivoReportado);

#endif