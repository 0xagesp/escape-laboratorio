#include "Laboratorio.h"
#include <cmath>
#include <iostream>
using namespace std;

lab::lab(){
    cargarmapa();
    construirGrafo();
}

void lab::cargarmapa(){
    hab.clear();
    puertas.clear();
    pasillos.clear();

    hab.push_back({0, "Criogenia", 32, 48, 160, 96, false});
    hab.push_back({1, "Laboratorio 1", 224, 48, 160, 96, false});
    hab.push_back({2, "Laboratorio 2", 416, 48, 160, 96, false});
    hab.push_back({3, "Almacen", 224, 224, 160, 96, false});
    hab.push_back({4, "Servidores", 416, 224, 160, 96, true});
    hab.push_back({5, "Ventilacion", 224, 400, 160, 96, false});
    hab.push_back({6, "Laboratorio 3", 416, 400, 160, 96, false});
    hab.push_back({7, "Control de Seguridad", 608, 400, 160, 96, true});
    hab.push_back({8, "Cuarto de Maquinas", 800, 400, 160, 96, false});
    hab.push_back({9, "Hangar", 992, 400, 160, 96, false});

    puertas.push_back({0, 0, 1, true, TipoAcceso::LIBRE, {192, 80, 32, 32}});
    puertas.push_back({1, 1, 2, false, TipoAcceso::TARJETA_AZUL, {384, 80, 32, 32}});
    puertas.push_back({2, 1, 3, true, TipoAcceso::LIBRE, {288, 144, 32, 80}});
    puertas.push_back({3, 2, 4, false, TipoAcceso::TARJETA_ROJA, {480, 144, 32, 80}});
    puertas.push_back({4, 3, 4, true, TipoAcceso::LIBRE, {384, 256, 32, 32}});
    puertas.push_back({5, 3, 5, false, TipoAcceso::HERRAMIENTA, {288, 320, 32, 80}});
    puertas.push_back({6, 4, 6, false, TipoAcceso::ENERGIA, {480, 320, 32, 80}});
    puertas.push_back({7, 5, 6, true, TipoAcceso::LIBRE, {384, 432, 32, 32}});
    puertas.push_back({8, 6, 7, true, TipoAcceso::LIBRE, {576, 432, 32, 32}});
    puertas.push_back({9, 7, 8, false, TipoAcceso::TARJETA_AZUL, {768, 432, 32, 32}});
    puertas.push_back({10, 8, 9, false, TipoAcceso::SALIDA, {960, 432, 32, 32}});
    puertas.push_back({11, 4, 7, true, TipoAcceso::LIBRE, {576, 256, 32, 32}});

    //horizontales
    pasillos.push_back({0, 0, 1, {192, 80, 32, 32}});
    pasillos.push_back({1, 1, 2, {384, 80, 32, 32}});
    pasillos.push_back({2, 1, 3, {288, 144, 32, 80}});
    pasillos.push_back({3, 2, 4, {480, 144, 32, 80}});
    pasillos.push_back({4, 3, 4, {384, 256, 32, 32}});
    pasillos.push_back({5, 3, 5, {288, 320, 32, 80}});
    pasillos.push_back({6, 4, 6, {480, 320, 32, 80}});

    //verticales
    pasillos.push_back({7, 5, 6, {384, 432, 32, 32}});
    pasillos.push_back({8, 6, 7, {576, 432, 32, 32}});
    pasillos.push_back({9, 7, 8, {768, 432, 32, 32}});
    pasillos.push_back({10, 8, 9, {960, 432, 32, 32}});

    //Servidores a control de seguridad
    pasillos.push_back({11, 4, 7, {576, 256, 32, 176}});
}

void lab::mostrarHab(){
    for(int i=0; i<hab.size(); i++){
        cout << "Habitacion: " << hab[i].nombre << endl;
        cout << "ID: " << hab[i].id << endl;
        cout << "Posicion: (" << hab[i].rectangulo.x << ", " << hab[i].rectangulo.y << ") " << endl;
        cout << endl;
    }
}

void lab::mostrarpuertas(){
    cout << "--- Puertas ---" << endl;
    for(int i=0; i<puertas.size(); i++){
        cout << "ID: " << puertas[i].id << endl;
        cout << "Conecta habitaciones: " << puertas[i].HabA << " y " << puertas[i].HabB << endl;
        cout << "Estado: " << (puertas[i].abierta ? "Abierta" : "Cerrada") << endl;
        cout << endl;
    }
}

void lab::mostrarpasillos(){
    cout << "--- Pasillos ---" << endl;
    for(int i=0; i<pasillos.size(); i++){
        cout << "ID: " << pasillos[i].id << endl;
        cout << "Posicion: (" << pasillos[i].rectangulo.x << ", " << pasillos[i].rectangulo.y << ") " << endl;
        cout << "Tamanio: " << pasillos[i].rectangulo.alto << "x" << pasillos[i].rectangulo.ancho << endl;
        cout << endl;
    }
}

void lab::construirGrafo(){
    grafo.limpiar();
    for(const PuertaH& puerta: puertas){
        if(puerta.abierta){
            int origen=puerta.HabA;
            int destino=puerta.HabB;
            float x1=hab[origen].rectangulo.centroX();
            float y1=hab[origen].rectangulo.centroY();
            float x2=hab[destino].rectangulo.centroX();
            float y2=hab[destino].rectangulo.centroY();
            float dx=x2-x1;
            float dy=y2-y1;
            float distancia=sqrt(dx*dx+dy*dy);
            grafo.Arista(origen, destino, distancia);
        }
    }
}

void lab::mostrarGrafo(){
    grafo.mostrarGrafo();
}

bool lab::abrirPuerta(int ID, TipoAcceso accesoDisponible){
    for(PuertaH& puerta: puertas){
        if(puerta.id==ID){
            if(puerta.abierta){
                return true;
            }
            if(puerta.acceso!=TipoAcceso::LIBRE && puerta.acceso!=accesoDisponible){
                return false;
            }
            puerta.abierta=true;
            construirGrafo();
            return true;
        }
    }
    return false;
}

int lab::zona(float x, float y) const{
    for(const Habitacion& habitacion: hab){
        if(habitacion.rectangulo.contienePunto(x, y)){
            return habitacion.id;
        }
    }
    return SIN_ZONA;
}

bool lab::transitable(float x, float y) const{
    for(const PuertaH& puerta: puertas){
        if(!puerta.abierta && puerta.rectangulo.contienePunto(x, y)){
            return false;
        }
    }
    for(const Habitacion& habitacion: hab){
        if(habitacion.rectangulo.contienePunto(x, y)){
            return true;
        }
    }
    for(const pasillo& pasillo: pasillos){
        if(pasillo.rectangulo.contienePunto(x, y)){
            return true;
        }
    }
    return false;
}

int lab::puertaCercana(float x, float y) const{
    int puertaMC=-1;
    float distanciaMin=DISTANCIA_INTERACCION;
    for(const PuertaH& puerta: puertas){
        float centroX=puerta.rectangulo.centroX();
        float centroY=puerta.rectangulo.centroY();
        float dx=x-centroX;
        float dy=y-centroY;
        float distancia=sqrt(dx*dx+dy*dy);
        if(distancia<=distanciaMin){
            distanciaMin=distancia;
            puertaMC=puerta.id;
        }
    }
    return puertaMC;
}

const std::vector<Habitacion>& lab::obtenerHabitaciones() const{
    return hab;
}
const std::vector<PuertaH>& lab::obtenerPuertas() const{
    return puertas;
}
const std::vector<pasillo>& lab::obtenerPasillos() const{
    return pasillos;
}

bool lab::jugadorMovimiento(float x, float y, float radio) const{
    if(!transitable(x, y)){
        return false;
    }
    if(!transitable(x-radio, y)) return false;
    if(!transitable(x+radio, y)) return false;
    if(!transitable(x, y-radio)) return false;
    if(!transitable(x, y+radio)) return false;

    if(!transitable(x-radio, y-radio)) return false;
    if(!transitable(x+radio, y-radio)) return false;
    if(!transitable(x-radio, y+radio)) return false;
    if(!transitable(x+radio, y+radio)) return false;

    return true;
}

std::vector<int> lab::BFS(int inicio){
    return grafo.BFS(inicio);
}
std::vector<int> lab::BFSruta(int inicio, int destino){
    return grafo.BFSruta(inicio, destino);
}
int lab::BFSdistancia(int inicio, int destino){
    return grafo.BFSDistancia(inicio, destino);
}

std::vector<bool> lab::DFSalcanzable(int inicio){
    return grafo.DFSAlcanzables(inicio);
}
std::vector<int> lab::DFSorden(int inicio){
    return grafo.DFSOrden(inicio);
}

std::vector<float> lab::Dijkstra(int inicio){
    return grafo.Dijkstra(inicio);
}
std::vector<int> lab::Dijkstraruta(int inicio, int destino){
    return grafo.DijkstraRuta(inicio, destino);
}