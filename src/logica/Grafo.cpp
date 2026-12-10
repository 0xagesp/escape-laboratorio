#include "Grafo.h"
#include <iostream>
#include <queue>
#include <algorithm>

Grafo::Grafo(){
    adyacencia.resize(NUM_ZONAS);
}

void Grafo::limpiar(){
    adyacencia.clear();
    adyacencia.resize(NUM_ZONAS);
}

void Grafo::Arista(int origen, int destino, float peso){
    if(origen<0 || origen>=NUM_ZONAS || destino<0 || destino>=NUM_ZONAS){
        std::cout << "Error: Vertices invalidos" << std::endl;
        return ;
    }
    adyacencia[origen].push_back({destino, peso});
    adyacencia[destino].push_back({origen, peso});
}

void Grafo::mostrarGrafo(){
    for(int i=0; i<adyacencia.size(); i++){
            std::cout << "Habitacion " << i << ": ";
            for(int j=0; j<adyacencia[i].size(); j++){
                std::cout << " -> " << adyacencia[i][j].first << "(Peso: " << adyacencia[i][j].second << ")";
            }
            std::cout << std::endl;
    }
}

std::vector<int> Grafo::BFS(int inicio){
    std::vector<int>recorrido;
    std::vector<bool> visitado(NUM_ZONAS, false);
    std::queue<int>cola;

    if(inicio<0 || inicio>=NUM_ZONAS){
        return recorrido;
    }

    visitado[inicio]=true;
    cola.push(inicio);

    while(!cola.empty()){
        int actual=cola.front();
        cola.pop();
        recorrido.push_back(actual);
        for(int i=0; i<adyacencia.size(); i++){
            int vecino=adyacencia[actual][i].first;
            if(!visitado[vecino]){
                visitado[vecino]=true;
                cola.push(vecino);
            }
        }
    }
    return recorrido;
}