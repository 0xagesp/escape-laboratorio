#pragma once
#include "TerminalBase.h"
class PanelSistemas{
private:
    TerminalBase generador;
    TerminalBase servidores;
    TerminalBase ventilacion;
public:
    PanelSistemas();
    bool repararGenerador();
    bool repararServidores();
    bool repararVentilacion();
    bool todosReparados()const;
};