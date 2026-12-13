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
}