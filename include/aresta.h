#ifndef ARESTA_H
#define ARESTA_H

class Aresta {
    private: 
        int origem;
        int destino;
    
    public:
        Aresta(int origem, int destino) {
            this->origem = origem;
            this->destino = destino;
        }

        int getOrigem() {
            return origem;
        }

        int getDestino() {
            return destino;
        }
};

#endif