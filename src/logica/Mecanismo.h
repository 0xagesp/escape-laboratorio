#pragma once
#include <string>
#include "Tipos.h"

class Mecanismo{
protected:
    std::string nombre;
    int zona;
    bool reparado;

public:
    Mecanismo(std::string nombre, int zona);

    virtual ~Mecanismo()=default;

    virtual bool cumpleCondicion()const=0;
    virtual bool interactuarTerminal()=0;

    bool estaReparado()const;
    std::string obtenerNombre()const;
    int obtenerZona()const;
};