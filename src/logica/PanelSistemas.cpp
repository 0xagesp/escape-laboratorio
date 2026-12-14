#include "PanelSistemas.h"
PanelSistemas::PanelSistemas(): generador("Generador",8),
      servidores("Servidores",4),
      ventilacion("Ventilacion",5),
      protocolo("Protocolo de Descontaminacion",7){}
bool PanelSistemas::repararGenerador(){
    if(generador.estaReparado())return false;
    return generador.interactuarTerminal();
}
bool PanelSistemas::repararServidores(){
     if(servidores.estaReparado())return false;
    return servidores.interactuarTerminal();
}
bool PanelSistemas::repararVentilacion(){
     if(ventilacion.estaReparado())return false;
    return ventilacion.interactuarTerminal();
}
bool PanelSistemas::todosReparados()const{
    return generador.estaReparado()&&
           servidores.estaReparado()&&
           ventilacion.estaReparado();
}
bool PanelSistemas::generadorRepearado()const{
    return generador.estaReparado();
}
bool PanelSistemas::servidoresReparados()const{
    return servidores.estaReparado();
}
bool PanelSistemas::ventilacionReparada()const{
    return ventilacion.estaReparado();
}
bool PanelSistemas::protocoloActivado()const{
    return protocolo.estaReparado();
}
bool PanelSistemas::puedeActivarProtocolo(bool tieneCodigo)const{
    return todosReparados()&&tieneCodigo&&!protocolo.estaReparado();
}

bool PanelSistemas::activarProtocolo(bool tieneCodigo){
    if(!puedeActivarProtocolo(tieneCodigo)){
        return false;
    }
    return protocolo.interactuarTerminal();
}
