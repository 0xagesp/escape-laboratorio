#pragma once
#include <string>
#include "Jugador.h"
#include "Inventario.h"
#include <iostream>
#include "Tipos.h"
using namespace std;
class Hud{
    private:
    int vidas;
    float tiempo;
    int zonaActual;
    string objetivo;
    public:
    Hud();
    void actualizar(const Jugador& jugador, float deltaTime);
    void establecerObjetivo(string nuevoObjeto);
    int obtenerVidas()const;
    float obtenerTiempo()const;
    int obtenerZona()const;
    string obtenerObjetivo()const;
};