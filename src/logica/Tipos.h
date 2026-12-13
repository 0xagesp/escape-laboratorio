#pragma once
#include <string>

const int NUM_ZONAS = 10;  //vertices del grafo
const int SIN_ZONA = -1; // para cuando no hay zona valida
const int VIDA_MAXIMA = 3; //total de vidas
const float TIEMPO_LIMITE = 180.0f; //tiempo para escapar

//velocidades por segundo(se multiplican por deltaTime)
const float VELOCIDAD_JUGADOR = 150.0f;
const float VELOCIDAD_ROBOT_PATRULLA = 85.0f;
const float VELOCIDAD_ROBOT_PERSECUCION = 120.0f;

//radios de colision e interaccion 
const float RADIO_JUGADOR = 11.0f;
const float RADIO_ROBOT = 12.0f;
const float DISTANCIA_INTERACCION = 38.0f;

//temporizador escudos e inmovilizacion 
const float TIEMPO_INVULNERABLE = 1.5f; //tiempo sin recibir daño
const float TIEMPO_ATURDIDO = 5.0f; //tiempo que el puslo paraliza los robots


struct Rect2d {
    float x;
    float y;
    float ancho;
    float alto;
    //x, y esquina superior izquierda del rectangulo (0,0)
    //ancho y alto que tanto se extienden hacia la derecha y hacia abajo

    bool contienePunto(float px, float py) const{
        return px >= x && px <= (x + ancho) && py >= y && py <= (y + alto);
    } // verificar si un punto px, py cae dentro o si esta al borde del rectangulo donde se encuentra(pasillo, habitacion, puesta)

    float centroX() const { return x + ancho * 0.5f;}
    float centroY() const { return y + alto *0.5f;}
    //calcular punto medio exacto del rectangulo sumando la mitad de ancho/alto a las esquina (0,0)

    //sobrecarga de operador == para saber si 2 rectangulos son iguales 
    bool operator==(const Rect2d& otro) const{
        return x == otro.x && y == otro.y && ancho == otro.ancho && alto == otro.alto; 
    }
};


//lo que pide cada puerta para desbloquearse
enum class TipoAcceso { LIBRE, TARJETA_AZUL, TARJETA_ROJA, HERRAMIENTA, ENERGIA, SALIDA};

//estado de la partida
enum class EstadoJuego { MENU, JUGANDO, VICTORIA, DERROTA};

//como se comportan los robots
enum class EstadoRobot { PATRULLA, PERSECUCION, ATURDIDO};