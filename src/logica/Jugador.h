#pragma once
#include "Entidad.h"
#include "Tipos.h"

class Jugador : public Entidad{
    private:
    int vidas;
    bool invulnerable;
    float tiempoInvulnerable;
    public:
    Jugador(float px, float py, int zona);
    void act(float deltaTime) override;
    void intentarMover(float dx, float dy, float deltaTime);
    void recibirDanio();
    void curar();
    int obtenerVidas() const;
    bool estaInvulnerable() const;
};
