#ifndef laboratorio_h
#define laboratorio_h
#include <iostream>
#include <vector>
using namespace std;

struct Habitacion{
    int id;
    string nombre;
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

class lab{
    private:
    vector<Habitacion> hab;
    vector<PuertaH> puertas;
    public:
    lab();

    void cargarmapa();
    void mostrarHab();
};

#endif