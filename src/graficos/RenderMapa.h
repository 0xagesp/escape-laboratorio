#ifndef RENDERMAPA_H
#define RENDERMAPA_H
#include <SFML/Graphics.hpp>
#include "src/logica/Laboratorio.h"

class RenderMapa{
    private:
    sf::RectangleShape formaHabitacion;
    sf::RectangleShape formaPasillo;
    sf::RectangleShape formaPuerta;

    public:
    RenderMapa();
    void dibujar(sf::RenderWindow& ventana, const lab& laboratorio);
};

#endif