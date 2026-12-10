#include "Grafo.h"
#include <iostream>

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