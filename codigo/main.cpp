#include <SFML/Graphics.hpp>
#include <optional> //para pollEvent() devuelve std::optional


int main(){
sf::RenderWindow ventana(sf::VideoMode({1280u, 720u}), "Escape del Laboratorio"); //declaracion de la ventana y tamaño en pixeles u de unsigned init
ventana.setFramerateLimit(60); //topa a 60 fps para no saturar

sf::Clock relojDelta; //mide cuantom tiempo pasa entre cada cuadro 

while (ventana.isOpen()) {
    float dt = relojDelta.restart().asSeconds();
    (void)dt; //temporal para que -wall -wextra no avise que aun no se usa
    //dt guarda los segundos que ytarda el fotograma angterior, sirve para mover al jugar y demas enemigos a la misma velocidad en cualquier pc

    while (const std::optional evento = ventana.pollEvent()){
        if (evento->is<sf::Event::Closed>()) {
            ventana.close();
        } else if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
            if(tecla->code == sf::Keyboard::Key::Escape) {
                ventana.close();
            }
        }
    }
    ventana.clear(sf::Color(15, 20, 30)); //pinta el fondo color azul obscuro

    ventana.display();
} //is<sf::Event::Closed detecta el clic en la x de la ventana y getIf<sf::Event::KeyPressed detecta si se pulsa la tecla escape, en cualquiera de los dos cierra la ventana



}