#ifndef SISTEMASEGURIDAD_H
#define SISTEMASEGURIDAD_H

#include "Alerta.h" //Estructura de Alerta
#include "MonticuloAlerta.h" //Monticulo para alertas
#include "Tipos.h" //Definiciones Principales
#include <vector>

class Robot;
class Entidad;
class lab;

class SisSeg{ //CLASE DE SISTEMA SEGURIDAD  
    private: 
    
        MontAlerta heap; //Monticulo de Asignacion: Monticulo de reportes
        std::vector<Robot*> robots; //Vector copia de Robots: Guarda la informacion de los Robots en Uso
        const lab* mapa = nullptr; //Clase Copia de Lab: guarda informacion del mapa sin alterarla
        float rEMP = DISTANCIA_INTERACCION;
        std::string ultimaAlerta = "Sin alertas";
        int priorMax = 1;
        
        float dEucl(float xa, float ya, float xb, float yb) const; //Distancia Euclediana:
        //Retorna un flotante b
        
        int sRobot(float x, float y) const; //Search Robot: 
        //Retorna el indice del Robot que se encuentra mas cercano
    public:
        SisSeg() = default ; //Constructor por defecto
        explicit SisSeg(const lab *mP); //Constructor por parametros
        //Como solo se necesita establecer la copia del laboratorio, usamos explicit
        //Para forzar el uso del constructor de clase

        void inRobot(Robot *r); //Funcion de insercion en el vector copia de Robot
        void setMap(const lab* mP); //Asigna la copia del mapa
        void report(const Alerta &alerta); //Agrega la alerta al monticulo propio
        void reportP(float x, float y, float t); //AGREGA EL AVISTAMIENTO DEL JUGADOR 
        //AL MONTICULO PROPIO, MAXIMA PRIORIDAD
        bool rVsP(const Entidad &p); //Funcion que retorna verdadero si el robot colisiona con el jugador
        void actualizar(float deltaTime);
        int stunRobot(float pX, float pY);
        bool alStandby()const;
        void cleanAl();
        void limpiarRobots();
        std::string ultimaAlertaTexto() const;

};

#endif