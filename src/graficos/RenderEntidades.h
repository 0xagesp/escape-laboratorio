#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Jugador.h"
#include "Objeto.h"
#include "Robot.h"
#include "Tipos.h"

class RenderEntidades {
private:
    float temporizadorParpadeo;
    bool visibleJugador;
    sf::Font fuente;
    bool fuenteCargada;

    sf::Color colorPorTipoObjeto(TipoAcceso tipo) const;
    sf::Color colorPorEstadoRobot(EstadoRobot estado) const;

public:
    RenderEntidades();

    bool cargarFuente(const std::string& rutaFuente);
    void actualizar(float deltaTime, const Jugador& jugador);

    void dibujar(
        sf::RenderWindow& ventana,
        const Jugador& jugador,
        const std::vector<Objeto>& objetos,
        const std::vector<Robot>& robots
    );
};
