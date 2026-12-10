#include "MonticuloAlerta.h"

bool MontAlerta::comp(const Alerta &a, const Alerta &b) const{ //a = Padre, b = Actual (Hijo)
                                                                //Retorna verdadero si a tiene menor prioridad que b
    if(a.prior != b.prior)  return a.prior > b.prior;

    return a.time > b.time;
}

void MontAlerta::up(int i){ 
    while(i > 0){
        int p = padre(i);
        
        if(comp(datos[p], datos[i])){
            Alerta temp = datos[i];
            datos[i] = datos[p];
            datos[p] = temp;
            i = p;
        }else{
            break;
        }
    }
}

void MontAlerta::insert(const Alerta &a){
    datos.push_back(a);

    int i = static_cast<int> (datos.size() - 1);

    up(i);

}

void MontAlerta::down(int n){ //Funciona junto a pop - hunde el elemento intercambiado en raiz
    
    int i = 0; //Indice del elemento a intercambiar en la comparacion
                    //inicializamos en 0 para funcionar el hundimiento

    int p  = n; //Buscamos la posicion del ultimo elemento
                //Lo guardamos en la variable de padre

    p = i; //Asignamos un 0 al indice del padre

    Alerta inter; //Copia de Alerta para INTERCAMBIO

    int left = hijoL(p); //Indice del Hijo Izquierdo
    int right = hijoR(p); //Indice del Hijo Derecho

    while(left <= n){
        
        if(comp(datos[p], datos[left])){ //Compara con el Hijo Izquierdo
            i = left;
        }

        if(right <= n && (comp(datos[p], datos[right]) && comp(datos[left], datos[right]))){   //VERIFICA QUE LA ALERTA en IZQ
                                                //SEA DE MAYOR PRIORIDAD QUE LA DE LA DER
            i = right;
        }
        
        if(p != i){
            inter = datos[i];
            datos[i] = datos[p];
            datos[p] = inter;
            p = i;
        }else{
            break;
        }

        left = hijoL(p);
        right = hijoR(p);
    }
}

void MontAlerta::pop(){
 
    Alerta last = datos.front(); //Guarda la informacion de la alerta a extraer

    //cout<<"Tarea: P"<<last.prior<<" | '"<<last.motivo<<" en "<<last.zoneId<<" terminada...\n";
    
    datos.front() = datos.back();
    datos.pop_back();

    int n = static_cast<int> (datos.size() - 1); //Indice del ultimo elemento
    down(n);

}