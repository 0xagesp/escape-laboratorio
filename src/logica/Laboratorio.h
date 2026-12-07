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

struct pasillo{
    int id;
    int x;
    int y;
    int ancho;
    int alto;
};

class lab{
    private:
    vector<Habitacion> hab;
    vector<PuertaH> puertas;
    vector<pasillo> pasillos; 
    public:
    lab();

    void cargarmapa();
    void mostrarHab();
    void mostrarpasillos();
};

#endif