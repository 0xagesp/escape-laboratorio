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
    void limpiar();
    void agregarObjeto(const Objeto& objeto);
    string recogerCercanos(Jugador& jugador);
    const vector<Objeto>& obtenerObjetos() const;
};