#pragma once
#include <vector>
#include "Alerta.h"

class MontAlerta { //Clase Monticulo para Alarmas
    private: 
        std::vector<Alerta> datos; //Vector para Datos

        bool comp(const Alerta &a, const Alerta &b) const; //CONDICION DE DESEMPATE ENTRE ALERTAS
        void up(int i); //Subir en el Monticulo - Recibe un Indice
        void down(int i); //Bajar en el Monticulo - -//-
        
        int padre(int i){ //Retorna el indice de la posicion del padre en el monticulo
            return (i-1)/2;
        }

    public: 
        MontAlerta() = default; //La instruccion Default Llama al constructor por defecto de <Vector> 
                            //dejando el vector vacio 

        void insert(const Alerta &a); //Funcion de Insercion
        Alerta extMax(); //Funcion de Extraccion
        const Alerta &seeMax() const; //Para ver el de mayor prioridad sin extraer 
                                      //Se pasa por referencia para no alterar el heap
        bool vacio() const; //Indica si la lista de alertas esta vacia
        int tam() const; //Retorna el numero de alertas guardadas
        void clean(); //Borra todas las alertas del Heap

};