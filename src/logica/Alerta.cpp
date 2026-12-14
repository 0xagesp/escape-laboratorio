#include "Alerta.h"

//CONSTRUCTOR POR DEFECTO - INICIALIZA CON PRIORIDAD 1, TIEMPO 0, SIN TENER ZONA y MOTIVO VACIO
Alerta::Alerta() : prior(1), time(0.0f), zoneId(SIN_ZONA), motivo(" ") {} 

//CONSTRUCTOR PARAMETRIZADO
Alerta::Alerta(int p, float t, int zId, std::string const &mot) : prior(p), time(t), zoneId(zId), motivo(mot) {}