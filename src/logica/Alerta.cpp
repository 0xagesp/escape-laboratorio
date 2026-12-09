#include "Alerta.h"

//CONSTRUCTOR POR DEFECTO - INICIALIZA CON PRIORIDAD 1, TIEMPO 0 y SIN TENER ZONA
Alerta::Alerta() : prior(1), time(0.0f), zoneId(SIN_ZONA) {} 

//CONSTRUCTOR PARAMETRIZADO
Alerta::Alerta(int p, float t, int zId) : prior(p), time(t), zoneId(zId) {}