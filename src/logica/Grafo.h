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

    std::vector<int>BFS(int inicio);
    std::vector<int>BFSruta(int inicio, int destino);
    int BFSDistancia(int inicio, int destino);

    std::vector<bool>DFSAlcanzables(int inicio);
    std::vector<int>DFSOrden(int inicio);

    std::vector<float>Dijkstra(int inicio);
    std::vector<int>DijkstraRuta(int inicio, int destino);
};

#endif