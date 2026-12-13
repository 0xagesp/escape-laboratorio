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
        int priorMax = 1;

        int buscarRobotCerca(float x, float y) const; //Funcion de Busqueda: 
        //Retorna el indice del Robot que se encuentra mas cercano
        
        float dEucl(float x1, float y1, float x2, float y2) const; //Distancia Euclediana:
        //Retorna la distancia entre zona de la alerta y el robot
        
    public:
        SisSeg() = default ; //Constructor por defecto
        explicit SisSeg(const lab *mP); //Constructor por parametros
        //Dada la naturaleza de Heap y Robots (contenedores)
        //Y que "mapa", "rEMP" y "priorMax" son inicializados de incio, 
        //se utiliza EXPLICIT con el constructor para forzar el uso 
        //del constructor de la clase

        void inRobot(Robot *r); //Funcion de insercion en el vector copia de Robot
        void setMap(lab* mP); //Asigna la copia del mapa
        void report(const Alerta &alerta); //Agrega la alerta al monticulo propio
        void reportP(float x, float y, double t); //AGREGA EL AVISTAMIENTO DEL JUGADOR 
        //AL MONTICULO PROPIO, MAXIMA PRIORIDAD
        void act(float deltaTime);
        void stunRobots(float pX, float pY);
        bool AlStandby()const;
        void cleanAl();

};

#endif