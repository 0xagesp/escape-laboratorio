#pragma once
#include "Entidad.h"
#include "Tipos.h"
#include "Inventario.h"
#include "Objeto.h"

class Jugador : public Entidad{
    private:
    int vidas;
    Inventario inventario;
    bool invulnerable;
    float tiempoInvulnerable;
    public:
    Jugador(float px, float py, int zona);
    void act(float deltaTime) override;
    void intentarMover(float dx, float dy, float deltaTime);
    void recibirDanio();
    void curar();
    int obtenerVidas() const;
    Inventario& obtenerInventario();
    const Inventario& obtenerInventario()const;
    bool estaInvulnerable() const;
    bool recogerObjeto(Objeto& objeto);
    bool usarObjeto(TipoAcceso tipo);
    bool estaVivo()const;
};
