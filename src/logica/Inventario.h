#pragma once
#include "Objeto.h"
class Inventario{
    private:
    static const int TAMANIO=11;
    struct Entrada{
        TipoAcceso tipo;
        int cantidad;
        bool ocupada;
    };
    Entrada tabla[TAMANIO];
    int funcioHash(TipoAcceso tipo)const;
    public:
    Inventario();
    void agregar(TipoAcceso tipo);
    bool tiene(TipoAcceso tipo)const;
    int obtenerCantidad(TipoAcceso tipo)const;
    bool usar(TipoAcceso tipo);
    Inventario& operator+=(const Objeto& objeto);
};