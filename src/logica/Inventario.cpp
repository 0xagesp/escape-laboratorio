#include "Inventario.h"
Inventario::Inventario(){
    for(int i=0; i<TAMANIO; i++){
        tabla[i].tipo=TipoAcceso::LIBRE;
        tabla[i].cantidad=0;
        tabla[i].ocupada=false;
    }
}
int Inventario::funcioHash(TipoAcceso tipo)const{
    int valor=static_cast<int>(tipo);
    return valor % TAMANIO;
}
void Inventario::agregar(TipoAcceso tipo){
    int posicion=funcioHash(tipo);
    for(int i=0;i<TAMANIO;i++){
        int indice=(posicion+i)%TAMANIO;
        if(!tabla[indice].ocupada){
            tabla[indice].tipo=tipo;
            tabla[indice].cantidad=1;
            tabla[indice].ocupada=true;
            return;
        }
        if(tabla[indice].tipo==tipo){
            tabla[indice].cantidad++;
            return;
        }
    }
}
bool Inventario::tiene(TipoAcceso tipo)const{
    int posicion=funcioHash(tipo);
    for(int i=0; i<TAMANIO;i++){
        int indice=(posicion+i)%TAMANIO;
        if(!tabla[indice].ocupada){
            return false;
        }
        if(tabla[indice].tipo==tipo&&tabla[indice].cantidad>0){
            return true;
        }
    }
    return false;
}
int Inventario::obtenerCantidad(TipoAcceso tipo)const{
    int posicion=funcioHash(tipo);
    for(int i=0;i<TAMANIO;i++){
        int indice=(posicion+i)%TAMANIO;
        if(!tabla[indice].ocupada){
            return 0;
        }
        if(tabla[indice].tipo==tipo){
            return tabla[indice].cantidad;
        }
    }
    return 0;
}
bool Inventario::usar(TipoAcceso tipo){
    int posicion=funcioHash(tipo);
    for(int i=0; i<TAMANIO;i++){
        int indice=(posicion+i)%TAMANIO;
        if(!tabla[indice].ocupada){
            return false;
        }
        if(tabla[indice].tipo==tipo&&tabla[indice].cantidad>0){
            tabla[indice].cantidad--;
            return true;
        }
    }
    return false;
}
Inventario& Inventario::operator+=(const Objeto& objeto){
    agregar(objeto.obtenerTipo());
    return *this;
}