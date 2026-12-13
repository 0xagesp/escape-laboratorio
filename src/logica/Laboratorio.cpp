#include "Laboratorio.h"
#include <cmath>
using namespace std;

lab::lab(){

}

void lab::cargarmapa(){
    hab.push_back({0, "Criogenia", 40, 60, 160, 100, false});
    hab.push_back({1, "Laboratorio 1", 240, 60, 160, 100, false});
    hab.push_back({2, "Laboratorio 2", 440, 60, 160, 100, false});
    hab.push_back({3, "Almacen", 240, 240, 160, 100, false});
    hab.push_back({4, "Servidores", 440, 240, 160, 100, true});
    hab.push_back({5, "Ventilacion", 240, 420, 160, 100, false});
    hab.push_back({6, "Laboratorio 3", 440, 420, 160, 100, false});
    hab.push_back({7, "Control de Seguridad", 640, 420, 160, 100, true});
    hab.push_back({8, "Cuarto de Maquinas", 840, 420, 160, 100, false});
    hab.push_back({9, "Hangar", 1040, 420, 160, 100, false});

    puertas.push_back({0, 0, 1, true, TipoAcceso::LIBRE, {200, 95, 40, 30}});
    puertas.push_back({1, 1, 2, false, TipoAcceso::TARJETA_AZUL, {400, 95, 40, 30}});
    puertas.push_back({2, 1, 3, true, TipoAcceso::LIBRE, {305, 160, 30, 80}});
    puertas.push_back({3, 2, 4, false, TipoAcceso::TARJETA_ROJA, {505, 160, 30, 80}});
    puertas.push_back({4, 3, 4, true, TipoAcceso::LIBRE, {400, 275, 40, 30}});
    puertas.push_back({5, 3, 5, false, TipoAcceso::HERRAMIENTA, {305, 340, 30, 80}});
    puertas.push_back({6, 4, 6, false, TipoAcceso::ENERGIA, {505, 340, 30, 80}});
    puertas.push_back({7, 5, 6, true, TipoAcceso::LIBRE, {400, 455, 40, 30}});
    puertas.push_back({8, 6, 7, true, TipoAcceso::LIBRE, {600, 455, 40, 30}});
    puertas.push_back({9, 7, 8, false, TipoAcceso::TARJETA_AZUL, {800, 455, 40, 30}});
    puertas.push_back({10, 8, 9, false, TipoAcceso::SALIDA, {1000, 455, 40, 30}});
    puertas.push_back({11, 4, 7, true, TipoAcceso::LIBRE, {600, 275, 30, 30}});

    //horizontales
    pasillos.push_back({0, 200, 95, 40, 30});
    pasillos.push_back({1, 400, 95, 40, 30});
    pasillos.push_back({2, 400, 275, 40, 30});
    pasillos.push_back({3, 400, 455, 40, 30});
    pasillos.push_back({4, 600, 455, 40, 30});
    pasillos.push_back({5, 800, 455, 40, 30});
    pasillos.push_back({6, 1000, 455, 40, 30});

    //verticales
    pasillos.push_back({7, 305, 160, 30, 80});
    pasillos.push_back({8, 505, 160, 30, 80});
    pasillos.push_back({9, 305, 340, 30, 80});
    pasillos.push_back({10, 505, 340, 30, 80});

    //Servidores a control de seguridad
    pasillos.push_back({11, 600, 275, 100, 30});
    pasillos.push_back({12, 685, 305, 30, 115});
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
    for(const PuertaH puerta: puertas){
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