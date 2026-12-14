#ifndef RENDERMAPA_H
#define RENDERMAPA_H
#include <SFML/Graphics.hpp>
#include "../logica/Laboratorio.h"
#include <optional>

class RenderMapa{
    private:
    sf::Texture texturaMapa;
    std::optional<sf::Sprite> spriteMapa;

    public:
    RenderMapa();
    void dibujar(sf::RenderWindow& ventana, const lab& laboratorio);
};

#endif