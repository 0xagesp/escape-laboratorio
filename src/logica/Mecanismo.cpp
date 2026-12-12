#include "Mecanismo.h"

Mecanismo::Mecanismo(std::string nombre, int zona){
    this->nombre=nombre;
    this->zona=zona;
    reparado=false;
}
bool Mecanismo::estaReparado()const{
    return reparado;
}
std::string Mecanismo::obtenerNombre()const{
    return nombre;
}
int Mecanismo::obtenerZona()const{
    return zona;
}