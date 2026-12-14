#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "../logica/Jugador.h"
#include "../logica/Objeto.h"
#include "../logica/Robot.h"
#include "../logica/Tipos.h"

class RenderEntidades {
    private:
        float tStun; //Timer Flash: temporizador de Paralizado
        bool vPl; //Visible Player: El jugador es visible?
        
        sf::Font fuente; //Font
        bool lFuente; //El font esta cargado?

        //TEXTURAS JUGADOR ==================================================
        sf::Texture txPl; //Texture del Jugador
        bool txPlLoad; //La textura del jugador esta cargada?
        
        //TEXTURAS ROBOTS ==================================================
        sf::Texture txRobotPatrol; //Textura: Patrulla
        sf::Texture txRobotChase; //Textura: Persecucion
        sf::Texture txRobotStun; //Textura: Aturdido
        bool txRobotPatrolLoad; //La texture de Patrulla para el Robot esta cargado?
        bool txRobotChaseLoad; //La texture de Persecucion para el Robot esta cargado?
        bool txRobotStunLoad; //La texture de Aturdido para el Robot esta cargado?
        
        //TEXTURAS OBJETOS  ==================================================
        sf::Texture txObFree; //Textura de Objeto (Libre)
        sf::Texture txObBlueC; //Textura de Objeto (Tarjeta Azul)
        sf::Texture txObRedC; //Textura de Objeto (Tarjeta Roja)
        sf::Texture txObTool; //Textura de Objeto (Herramienta)
        sf::Texture txObEn; //Textura de Objeto (Energia)
        sf::Texture txObExit; //Textura de Objeto (Salida)
        
        bool txObFreeLoad; //La Textura de Objeto (Libre) esta cargada?
        bool txObBlueCLoad; //La Textura de Objeto (Tarjeta Azul) esta cargada?
        bool txObRedCLoad; //La Textura de Objeto (Tarjeta Roja) esta cargada?
        bool txObToolLoad; //La Textura de Objeto (Herramienta) esta cargada?
        bool txObEnLoad; //La Textura de Objeto (Energia) esta cargada?
        bool txObExitLoad; //La textura de Objeto (Salida) esta cargada?

        sf::Color colorOb(TipoAcceso tipo) const; //Asigna un color a cada objeto si no existe un png
        sf::Color colorSRobot(EstadoRobot estado) const; //Asigna un color al Robot (o a su sprite) segun su estado
        const sf::Texture* txTipoObjeto(TipoAcceso tipo) const; //Retorna un puntero a la imagen png utilizada para saber si carga o colorea
        void scaleAndCenter(sf::Sprite& sprite, const sf::Texture& textura, float radio) const; //Toma la imagen, la centra y la escala segun
        //el radio de la Entidad (Robot o jugador)

    public:
        RenderEntidades(); //Llama al constructor

        bool loadFont(const std::string& rutaFuente);

        bool loadTxPersonajes( //CARGA LA TEXTURA DE JUGADOR Y ROBOTS
            const std::string& rPlayer,
            const std::string& rRobotPatrol,
            const std::string& rRobotChase,
            const std::string& rRobotStun
        );

        bool loadTxItems( //CARGA LAS TEXTURAS DE LOS ITEMS
            const std::string& rItemBlueC,
            const std::string& rItemRedC,
            const std::string& rItemTool,
            const std::string& rItemEnergy,
            const std::string& rItemExit,
            const std::string& RItemFree = ""
        );
            
        void parpadeo(float deltaTime, const Jugador& jugador); //FUNCION DE PARPADEO INVULNERABILIDAD

        void dibujar(sf::RenderWindow &ventana, const Jugador &player, //DIBUJA TODAS LAS COSAS EN PANTALLA
        const std::vector<Objeto> &objetos, const std::vector<Robot> &robots);

};
/*chaxx wuz here*/