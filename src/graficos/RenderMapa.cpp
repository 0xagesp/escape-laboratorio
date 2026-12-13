#include "RenderMapa.h"

RenderMapa::RenderMapa(){
    if(!texturaMapa.loadFromFile("Assets/escape-de-laboratorio.png")){
        std::cout << "Error al abrir el mapa" << std::endl;
        return;
    }
    spriteMapa.emplace(texturaMapa);
    std::cout << "Mapa cargado correctamente" << std::endl;
}

void RenderMapa::dibujar(sf::RenderWindow& ventana, const lab& laboratorio){
    if(spriteMapa.has_value()){
        ventana.draw(*spriteMapa);
    }
    for(const Habitacion& h: laboratorio.obtenerHabitaciones()){
        sf::RectangleShape forma;
        forma.setPosition({h.rectangulo.x, h.rectangulo.y});
        forma.setSize({h.rectangulo.ancho, h.rectangulo.alto});
        forma.setFillColor(sf::Color::Transparent);
        forma.setOutlineColor(sf::Color::Yellow);
        forma.setOutlineThickness(2);
        ventana.draw(forma);
    }
    
    for(const pasillo& p: laboratorio.obtenerPasillos()){
        sf::RectangleShape forma;
        forma.setPosition({p.rectangulo.x, p.rectangulo.y});
        forma.setSize({p.rectangulo.ancho, p.rectangulo.alto});
        forma.setFillColor(sf::Color::Transparent);
        forma.setOutlineColor(sf::Color::Cyan);
        forma.setOutlineThickness(2);
        ventana.draw(forma);
    }

    for(const PuertaH& puerta: laboratorio.obtenerPuertas()){
        sf::RectangleShape forma;
        forma.setPosition({puerta.rectangulo.x, puerta.rectangulo.y});
        forma.setSize({puerta.rectangulo.ancho, puerta.rectangulo.alto});
        forma.setFillColor(sf::Color::Transparent);
        forma.setOutlineColor(puerta.abierta ? sf::Color(0, 255, 0, 100)  : sf::Color(255, 0, 0, 100));
        forma.setOutlineThickness(3);
        ventana.draw(forma);
    }
}