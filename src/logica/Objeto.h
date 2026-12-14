#pragma once
#include <iostream>
#include "Entidad.h"
#include "Tipos.h"
#include <string>
using namespace std;
class Objeto : public Entidad{
    private:
    string nombre;
    TipoAcceso tipo;
    bool recogido;
    public:
    Objeto(float px, float py, int zona, string nombre, TipoAcceso tipo);
    void act(float deltaTime)override;
    void recoger();
    bool yarecogido()const;
    string obnombre()const;
    TipoAcceso obtenerTipo()const;
};