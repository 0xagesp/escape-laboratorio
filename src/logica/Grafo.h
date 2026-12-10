#ifndef GrafoH
#define GrafoH
#include "Tipos.h"

#include <iostream>
#include <vector>
#include <utility>

class Grafo{
    private:
    std::vector<std::vector<std::pair<int, float>>>adyacencia;

    public:
    Grafo();

    void limpiar();
    void Arista(int origen, int destino, float peso);
    void mostrarGrafo();
};

#endif