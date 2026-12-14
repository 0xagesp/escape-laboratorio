#pragma once
#include <string>
#include "Jugador.h"
#include "Inventario.h"
#include <iostream>
#include "Tipos.h"
#include <SFML/Graphics.hpp>
#include "PanelSistemas.h"
#include <vector>
using namespace std;
class Hud{
    private:
    int vidas;
    float tiempo;
    int zonaActual;
    string objetivo;
    int tarjetaAzul;
    int tarjetaRoja;
    int herramientas;
    int energia;
    bool generadorListo;
    bool servidoresListos;
    bool ventilacionLista;
    bool protocoloListo;
    string alerta;
    string estadoJugador;
    vector<int> rutaDijkstra;
    public:
    Hud();
    void actualizar(const Jugador& jugador, float tiempoRestante);
    void actualizarInventario(const Inventario& inventario);
    void actualizarJugador(const Jugador& jugador);
    void establecerObjetivo(string nuevoObjeto);
    void dibujar(sf::RenderWindow& ventana, sf::Font& fuente);
    int obtenerVidas()const;
    float obtenerTiempo()const;
    int obtenerZona()const;
    string obtenerObjetivo()const;
    void actualizarObjetivos(const PanelSistemas& sistemas);
    void establecerAlerta(string nuevaAlerta);
    void actualizarRutaDijkstra(const vector<int>& ruta);
};