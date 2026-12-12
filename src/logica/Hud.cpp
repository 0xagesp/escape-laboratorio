#include "Hud.h"
Hud::Hud(){
    vidas=VIDA_MAXIMA;
    tiempo=TIEMPO_LIMITE;
    zonaActual=SIN_ZONA;
    objetivo="Reparar los sistemas";
}
void Hud::actualizar(const Jugador& jugador,float deltaTime){
    vidas=jugador.obtenerVidas();
    zonaActual=jugador.obtenerZona();
    if(tiempo>0){
        tiempo-=deltaTime;
    }
    if(tiempo<0){
        tiempo=0;
    }
}
void Hud::establecerObjetivo(std::string nuevoObjetivo){
    objetivo=nuevoObjetivo;
}
int Hud::obtenerVidas()const{
    return vidas;
}
float Hud::obtenerTiempo()const{
    return tiempo;
}
int Hud::obtenerZona()const{
    return zonaActual;
}
std::string Hud::obtenerObjetivo()const{
    return objetivo;
}