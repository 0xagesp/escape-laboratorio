#pragma once
#include "Tipos.h"

struct Alerta{
    int prior; //Nivel de prioridad (1-5): 1 es el de mayor prioridad, 
                //trabajamos con MinHeap
    float time; //Marca de Tiempo (cuando sucedio)
    int zoneId; //Id del nodo (cuarto) donde sucedio
    std::string motivo; //Titulo(Motivo) de la Alerta 

    Alerta(); //Constructor sin parametros
    Alerta(int p, float t, int zId, std::string const &mot); //Constructor Parametrizado

};