#pragma once
#include "Mecanismo.h"
class TerminalBase : public Mecanismo{
protected:
    bool activada;
public:
    TerminalBase(std::string nombre, int zona);
    bool cumpleCondicion()const override;
    bool interactuarTerminal()override;
};