#include "Grafo.h"
#include <iostream>
#include <queue>
#include <algorithm>
#include <stack>
#include <limits>
#include <functional>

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
        for(int i=0; i<adyacencia[actual].size(); i++){
            int vecino=adyacencia[actual][i].first;
            if(!visitado[vecino]){
                visitado[vecino]=true;
                cola.push(vecino);
            }
        }
    }
    return recorrido;
}

std::vector<int> Grafo::BFSruta(int inicio, int destino){
    std::vector<int>ruta;
    std::vector<bool>visitado(NUM_ZONAS, false);
    std::vector<int>padre(NUM_ZONAS, -1);
    std::queue<int>cola;
    
    if(inicio<0 || inicio>=NUM_ZONAS || destino<0 || destino>=NUM_ZONAS){
        return ruta;
    }

    visitado[inicio]=true;
    cola.push(inicio);
    while(!cola.empty()){
        int actual=cola.front();
        cola.pop();
        if(actual==destino){
            break;
        }
        for(int i=0; i<adyacencia[actual].size(); i++){
            int vecino=adyacencia[actual][i].first;
            if(!visitado[vecino]){
                visitado[vecino]=true;
                padre[vecino]=actual;
                cola.push(vecino);
            }
        }
    }
    if(!visitado[destino]){
        return ruta;
    }
    int actual=destino;
    while(actual!=-1){
        ruta.push_back(actual);
        actual=padre[actual];
    }
    std::reverse(ruta.begin(), ruta.end());
    return ruta;
}

int Grafo::BFSDistancia(int inicio, int destino){
    std::vector<int>distancia(NUM_ZONAS, -1);
    std::queue<int> cola;

    if(inicio<0 || inicio>=NUM_ZONAS || destino<0 || destino>=NUM_ZONAS){
        return -1;
    }

    distancia[inicio]=0;
    cola.push(inicio);

    while(!cola.empty()){
        int actual=cola.front();
        cola.pop();

        if(actual==destino){
            return distancia[actual];
        }

        for(int i=0; i<adyacencia[actual].size(); i++){
            int vecino=adyacencia[actual][i].first;
            if(distancia[vecino]==-1){
                distancia[vecino]=distancia[actual]+1;
                cola.push(vecino);
            }
        }
    }
    return -1;
}

std::vector<int> Grafo::DFSOrden(int inicio){
    std::vector<int> recorrido;
    std::vector<bool> visitado(NUM_ZONAS, false);
    std::stack<int> pila;
    if(inicio<0 || inicio>=NUM_ZONAS){
        return recorrido;
    }
    pila.push(inicio);
    while(!pila.empty()){
        int actual=pila.top();
        pila.pop();
        if(visitado[actual]){
            continue;
        }
        visitado[actual]=true;
        recorrido.push_back(actual);
        for(int i=adyacencia[actual].size()-1; i>=0; i--){
            int vecino=adyacencia[actual][i].first;
            if(!visitado[vecino]){
                pila.push(vecino);
            }
        }
    }
    return recorrido;
}

std::vector<bool> Grafo::DFSAlcanzables(int inicio){
    std::vector<bool> alcanzables(NUM_ZONAS, false);
    std::vector<int> recorrido=DFSOrden(inicio);
    for(int i=0; i<recorrido.size(); i++){
        int habitacion=recorrido[i];
        alcanzables[habitacion]=true;
    }
    return alcanzables;
}

std::vector<float> Grafo::Dijkstra(int inicio){
    if(inicio<0 || inicio>=adyacencia.size()){
        return {};
    }

    std::vector<float> distancias(adyacencia.size(), std::numeric_limits<float>::infinity());
    std::priority_queue<std::pair<float, int>, std::vector<std::pair<float, int>>, std::greater<std::pair<float, int>>> pendientes;
    distancias[inicio]=0;
    pendientes.push({0, inicio});
    while(!pendientes.empty()){
        float distanciaActual=pendientes.top().first;
        int actual=pendientes.top().second;
        pendientes.pop();
        if(distanciaActual<distancias[actual])
            continue;

        for(auto vecino: adyacencia[actual]){
            int destino=vecino.first;
            float peso=vecino.second;
            float nuevaDistancia=distanciaActual+peso;
            if(nuevaDistancia<distancias[destino]){
                distancias[destino]=nuevaDistancia;
                pendientes.push({nuevaDistancia, destino});
            }
        }
    }
    return distancias;
}

std::vector<int> Grafo::DijkstraRuta(int inicio, int destino){
    if(inicio<0 || inicio>=NUM_ZONAS || destino<0 || destino>=NUM_ZONAS){
        return {};
    }
    std::vector<float> distancias(adyacencia.size(), std::numeric_limits<float>::infinity());
    std::vector<int> padre(adyacencia.size(), -1);
    std::priority_queue<std::pair<float, int>, std::vector<std::pair<float, int>>, std::greater<std::pair<float, int>>> pendientes;
    distancias[inicio]=0;
    pendientes.push({0, inicio});
    while(!pendientes.empty()){
        float distanciaActual=pendientes.top().first;
        int actual=pendientes.top().second;
        pendientes.pop();
        if(distanciaActual>distancias[actual]){
            continue;
        }
        if(actual==destino){
            break;
        }
        for(auto vecino: adyacencia[actual]){
            int siguiente=vecino.first;
            float peso=vecino.second;
            float nuevaDistancia=distanciaActual+peso;
            if(nuevaDistancia<distancias[siguiente]){
                distancias[siguiente]=nuevaDistancia;
                padre[siguiente]=actual;
                pendientes.push({nuevaDistancia, siguiente});
            }
        }
    }
    if(distancias[destino]==std::numeric_limits<float>::infinity())
        return {};

    std::vector<int>ruta;
    int actual=destino;
    while(actual!=-1){
        ruta.push_back(actual);
        actual=padre[actual];
    }
    std::reverse(ruta.begin(), ruta.end());
    return ruta;
}