#ifndef laboratorio_h
#define laboratorio_h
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
    int HabA;
    int HabB;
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
    bool jugadorMovimiento(float x, float y, float radio) const;

    //algoritmos de busqueda
    std::vector<int> BFS(int inicio);
    std::vector<int> BFSruta(int inicio, int destino);
    int BFSdistancia(int inicio, int destino);

    std::vector<bool> DFSalcanzable(int inicio);
    std::vector<int> DFSorden(int inicio);

    std::vector<float> Dijkstra(int inicio);
    std::vector<int> Dijkstraruta(int inicio, int destino);
};

#endif