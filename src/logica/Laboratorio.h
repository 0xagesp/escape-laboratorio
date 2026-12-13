#ifndef laboratorio_h
#define laboratorio_h
#include <iostream>
#include <vector>
#include "Tipos.h"
#include "Grafo.h"

struct Habitacion{
    int id;
    std::string nombre;
    Rect2d rectangulo;
    bool tieneCamara;
};

struct PuertaH{
    int id;
    int HabA;
    int HabB;
    bool abierta;
    TipoAcceso acceso;
    Rect2d rectangulo;
};

struct pasillo{
    int id;
    Rect2d rectangulo;
};

class lab{
    private:
    std::vector<Habitacion> hab;
    std::vector<PuertaH> puertas;
    std::vector<pasillo> pasillos; 
    Grafo grafo;
    public:
    lab();

    void cargarmapa();
    void mostrarHab();
    void mostrarpuertas();
    void mostrarpasillos();

    void construirGrafo();
    void mostrarGrafo();
    bool abrirPuerta(int ID, TipoAcceso accesoDisponible);
    int zona(float x, float y) const;
    bool transitable(float x, float y) const;
    int puertaCercana(float x, float y) const;
    const std::vector<Habitacion>& obtenerHabitaciones() const;
    const std::vector<PuertaH>& obtenerPuertas() const;
    const std::vector<pasillo>& obtenerPasillos() const;
};

#endif