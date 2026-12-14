#pragma once
#include <vector>
#include "Alerta.h"
    
class MontAlerta { //Clase Monticulo para Alertas
    private: 
        std::vector<Alerta> datos; //Vector para Datos

        bool comp(const Alerta &a, const Alerta &b) const; //CONDICION DE DESEMPATE ENTRE ALERTAS
        void up(int i); //Flotado: Subir en el Monticulo - Recibe un Indice
        void down(int n); //Hundimiento: Bajar en el Monticulo - -//-
        
        int padre(int i){ //Retorna el indice de la posicion del padre en el monticulo
            return (i-1)/2;
        }

        int hijoL(int i){ //HijoIzquierdo
            return (i*2) + 1;
        }
        
        int hijoR(int i){ //HijoDerecho
            return (i*2) + 2;
        }

    public: 
        MontAlerta() = default; //La instruccion Default Llama al constructor por defecto de <Vector> 
                            //dejando el vector vacio (este es el unico dato miembro de MontAlerta) 

        void insert(const Alerta &a); //Funcion de Insercion
        void pop(); //Funcion de Extraccion

        const Alerta &sTop() const; //ShowTop: para ver el de mayor prioridad sin extraer 
                                      //Se pasa por referencia para no alterar el monticulo
        bool vacio() const; //Indica si la lista de alertas esta vacia
        int tam() const; //Retorna el numero de alertas guardadas
        void clean(); //Borra todas las alertas del Heap

        /*void printOrd ()const;*/ //FUNCION DE PRUEBA:Imprime el monticulo por indice consecutivo 

};