#include "PanelSistemas.h"
PanelSistemas::PanelSistemas(): generador("Generador",3),
      servidores("Servidores",5),
      ventilacion("Ventilacion",6){
}
bool PanelSistemas::repararGenerador(){
    return generador.interactuarTerminal();
}
bool PanelSistemas::repararServidores(){
    return servidores.interactuarTerminal();
}
bool PanelSistemas::repararVentilacion(){
    return ventilacion.interactuarTerminal();
}
bool PanelSistemas::todosReparados()const{
    return generador.estaReparado()&&
           servidores.estaReparado()&&
           ventilacion.estaReparado();
}