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

class lab{
    private:
    vector<Habitacion> hab;
    public:
    lab();

    void cargarmapa();
    void mostrarHab();
};

#endif