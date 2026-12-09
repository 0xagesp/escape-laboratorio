#pragma once
#include "Tipos.h"

struct Alerta{
    int prior; //Nivel de prioridad (1-5)
    float time; //Marca de Tiempo (cuando sucedio)
    int zoneId; //Id del nodo (cuarto) donde sucedio

    Alerta(); //Constructor sin parametros
    Alerta(int p, float t, int zId);

};