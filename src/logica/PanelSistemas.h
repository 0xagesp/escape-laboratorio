#pragma once
#include "TerminalBase.h"
class PanelSistemas{
private:
    TerminalBase generador;
    TerminalBase servidores;
    TerminalBase ventilacion;
    TerminalBase protocolo;
public:
    PanelSistemas();
    bool repararGenerador();
    bool repararServidores();
    bool repararVentilacion();
    bool generadorRepearado()const;
    bool servidoresReparados()const;
    bool ventilacionReparada()const;
    bool todosReparados()const;
    bool activarProtocolo(bool tieneCodigo);
    bool protocoloActivado()const;
    bool puedeActivarProtocolo(bool tieneCodigo)const;
};