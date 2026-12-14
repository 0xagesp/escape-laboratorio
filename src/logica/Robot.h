#pragma once

#include <queue>
#include <vector>
#include "Entidad.h"
#include "Tipos.h"

class Robot : public Entidad {
private:
    int idRobot;
    EstadoRobot estadoActual;
    float tiempoAturdido;
    int zonaObjetivo; // adonde persigue
    int zonaSiguiente; // proximo cuarto al que camina
    float metaX;
    float metaY;
    bool tieneMeta;
    std::queue<int> patrulla; // cola FIFO que rota zona por zona
    std::vector<int> rutaNormal; // copia fija para poder reiniciar la partida

public:
    // robot hereda de entidad, asi que ya incluye x,y,radio,zonaAct y colisiones
    Robot(int id, float px, float py, const std::vector<int>& rutaPatrulla);
    ~Robot() override = default;

    void reiniciar(float px, float py);
    void act(float deltaTime) override; // metodo virtual de entidad para aturdimiento o avance hacia (metaX, metaY)
    void perseguir(int nuevaZonaObjetivo); // cambia a perseccucion, no entra en zona 0 porque es refugio
    void volverAPatrullar();
    void aturdir(float segundos = TIEMPO_ATURDIDO);
    int siguienteZonaAPatrullar();
    void establecerMeta(float mx, float my, int proxZona); // fija la ruta que sigue el robot
    bool llegoAMeta(float tolerancia = 4.0f) const;

    // para leerlos aunque esten en private sin modificar
    int obtenerId() const;
    EstadoRobot obtenerEstado() const;
    float obtenerTiempoAturdido() const;
    int obtenerZonaObjetivo() const;
    int obtenerZonaSiguiente() const;
    float velocidadActual() const;
    bool estaActivo() const;
};