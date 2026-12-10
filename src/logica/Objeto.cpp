#include "Objeto.h"
#include <iostream>
using namespace std;
Objeto::Objeto(float px, float py, int zona, string nombre, TipoAcceso tipo)
:Entidad(px, py, 8.0f, zona), nombre(nombre), tipo(tipo),
recogido(false){
}
void Objeto::act(float deltaTime){

}
void Objeto::recoger(){
    recogido=true;
}
bool Objeto::yarecogido()const{
    return recogido;
}
string Objeto::obnombre()const{
    return nombre;
}
TipoAcceso Objeto::obtenerTipo()const{
    return tipo;
}
