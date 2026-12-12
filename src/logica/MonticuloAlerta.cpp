#include "MonticuloAlerta.h"
#include <iostream>

bool MontAlerta::comp(const Alerta &a, const Alerta &b) const{ //FUNCION DE DESEMPATE 
    //a = Padre, b = Actual (Hijo)
    if(a.prior != b.prior) return a.prior > b.prior; //Si no tienen la misma prioridad, retorna
                                                    //Verdadero si (a) tiene mayor no. de prioridad que (b)
                                                    //(Si b tiene que ir antes en el monticulo)

    return a.time > b.time; //Retorna verdadero si (a) llego despues de (b)

}

void MontAlerta::up(int i){ //FUNCION DE FLOTAR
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

void MontAlerta::insert(const Alerta &a){ //FUNCION DE INSERCION
    datos.push_back(a);

    int i = static_cast<int> (datos.size() - 1);

    up(i);

}

void MontAlerta::down(int n){//FUNCION DE HUNDIMIENTO

    int p = 0;

    //Posiciones del Elemento hijo izquierdo y derecho
    int l = hijoL(p);
    int r = hijoR(p); 
    int m = p; //Posicion del elemento de mayor prioridad entre los hijos

    Alerta aux; //Variable Auxiliar de Intercambio

    while(true){

        if(l <= n && comp(datos[p], datos[l])) m = l;

        if(r <= n && comp(datos[m], datos[r])) m = r;
        
        if(p != m){
            aux = datos[p];
            datos[p] = datos[m];
            datos[m] = aux;
            p = m;
        }else{ break; }

        l = hijoL(p);
        r = hijoR(p);
    }
  
}

void MontAlerta::pop(){ //FUNCION DE EXTRACCION
    if(datos.empty()){ 
        return;
    }

    datos.front() = datos.back();
    datos.pop_back();

    if(!datos.empty()) down(static_cast <int> (datos.size() - 1));

}

bool MontAlerta::vacio() const{ return datos.empty(); } //FUNCION DE (vacio?)

const Alerta &MontAlerta::sTop() const{ //FUNCION DE EXTRAER EL PRIMERO EN EL MONTICULO
    return datos.front();
}

int MontAlerta::tam() const{ return static_cast<int> (datos.size()); } //FUNCINO DE RETORNO DE TAMANIO

void MontAlerta::clean() { //FUNCION DE VACIADO
    while(!datos.empty()) datos.pop_back();
    //cout<<"No quedan mas tareas por completar...\n";
}

/*void MontAlerta::printOrd() const{ //FUNCION DE PRUEBA:IMPRIMIR TODO EL MONTICULO POR INDICE CONSECUTIVO
    std::cout<<"Monticulo =====\n\n"
    <<"n |Prior||Time ||Motivo \n";
    for(size_t i = 0; i<datos.size(); i++){
        std::cout<<i<<" | ("<<datos[i].prior<<") || ("<<datos[i].time<<") || "<<datos[i].motivo<<" \n";
    }

    std::cout<<"\n\n";

}*/
