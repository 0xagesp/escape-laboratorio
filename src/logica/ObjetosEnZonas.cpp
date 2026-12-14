#include "ObjetosEnZonas.h"
#include <cmath> 
#include <cstddef>
void ObjetosEnZonas::limpiar() {
    objetos.clear();
}
void ObjetosEnZonas::agregarObjeto(const Objeto& objeto){
    objetos.push_back(objeto);
}
std::string ObjetosEnZonas::recogerCercanos(Jugador& jugador){
    for(std::size_t i=0;i<objetos.size();i++){
        if(!objetos[i].yarecogido()&&jugador.obtenerZona()==objetos[i].obtenerZona()){
            float dx=jugador.obtenerX()-objetos[i].obtenerX();
            float dy=jugador.obtenerY()-objetos[i].obtenerY();
            float distancia=sqrt(dx*dx+dy*dy);
            if(distancia<=DISTANCIA_INTERACCION){
                jugador.recogerObjeto(objetos[i]);
                return objetos[i].obnombre();
            }
        }
    }
    return "";
}
const std::vector<Objeto>& ObjetosEnZonas::obtenerObjetos() const{
        return objetos;
    }