#pragma once
#include <vector>
#include "Objeto.h"
#include "Jugador.h"
#include "Inventario.h"
#include <iostream>
using namespace std;
class ObjetosEnZonas{
    private:
    vector<Objeto> objetos;
    public:
    void agregarObjeto(const Objeto& objeto);
    void recogerCercanos(const Jugador& jugador, Inventario& inventario);
};