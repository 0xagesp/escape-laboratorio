#ifndef laboratorio_h
#define laboratorio_h
#include <iostream>
#include <vector>
#include <Tipos.h>

struct Habitacion{
    int id;
    std::string nombre;
    int x;
    int y;
    float ancho;
    float alto;
};

struct PuertaH{
    int id;
    int HabA;
    int HabB;
    bool abierta;
};

struct pasillo{
    int id;
    int x;
    int y;
    int ancho;
    int alto;
};

class lab{
    private:
    std::vector<Habitacion> hab;
    std::vector<PuertaH> puertas;
    std::vector<pasillo> pasillos; 
    public:
    lab();

    void cargarmapa();
    void mostrarHab();
    void mostrarpasillos();
};

#endif