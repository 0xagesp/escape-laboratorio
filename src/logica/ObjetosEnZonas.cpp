#include "ObjetosEnZonas.h"
#include <cmath>
void ObjetosEnZonas::agregarObjeto(const Objeto& objeto){
    objetos.push_back(objeto);
}
void ObjetosEnZonas::recogerCercanos(const Jugador& jugador, Inventario& inventario){
    for(int i=0;i<objetos.size();i++){
        if(!objetos[i].yarecogido()&&jugador.obtenerZona()==objetos[i].obtenerZona()){
            float dx=jugador.obtenerX()-objetos[i].obtenerX();
            float dy=jugador.obtenerY()-objetos[i].obtenerY();
            float distancia=sqrt(dx*dx+dy*dy);
            if(distancia<=DISTANCIA_INTERACCION){
                inventario+=objetos[i];
                objetos[i].recoger();
                return;
            }
        }
    }
}