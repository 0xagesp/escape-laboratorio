#pragma once 
#include <cmath>
#include <cstddef>
#include <queue>
#include<vector>
#include "Entidad.h"
#include "Tipos.h"

class Robot : public Entidad {
    private:
    int idRobot;
    EstadoRobot estadoActual;
    float tiempoAturdido;
    int zonaObjetivo;
    int zonaSiguiente;
    float metaX;
    float metaY;
    bool tieneMeta;
    std::queue<int> patrulla;
    std::vector<int> rutaNormal;

    public:
    Robot(int id, float px, float py, const std::vector<int>& rutaPatrulla)
    :Entidad (px, py, RADIO_ROBOT, 1), idRobot(id), estadoActual(EstadoRobot::PATRULLA),
    tiempoAturdido(0.0f), zonaObjetivo(SIN_ZONA), zonaSiguiente(SIN_ZONA), metaX(px),metaY(py),
    tieneMeta(false), rutaNormal(rutaPatrulla){ segurdiad(px, py);
    }

    ~Robot() override = default;

    void segurdiad (float px, float py){
        while(!patrulla.empty()){
            patrulla.pop();
        }
        for(std::size_t i = 0; i<rutaNormal.size(); i++){
            patrulla.push(rutaNormal[i]);
        }

        if(!rutaNormal.empty()){
            zonaAct = rutaNormal[0];//rota el cuarto inicial al final para avanzar al segundo
            int frente = patrulla.front();
            patrulla.pop();
            patrulla.push(frente);
        }else {
            zonaAct = 1;
        }

        x = px;
        y = py;
        radio = RADIO_ROBOT;
        metaX = px;
        metaY = py;
        tieneMeta = false;
        zonaObjetivo = SIN_ZONA;
        zonaSiguiente = SIN_ZONA;
        tiempoAturdido = 0.0f;
        estadoActual = EstadoRobot::PATRULLA;
    }

    //metodo virtual  de entidad para aturdimiento o avance hacia (metaX, metaY)
    void act(float deltaTime) override{
        if(deltaTime <= 0.0f){
            return;
        }

        //si esta aturdido se pausa y descuenta el tiempo
        if(estadoActual == EstadoRobot::ATURDIDO){
            tiempoAturdido -= deltaTime;
            if(tiempoAturdido <= 0.0f){ 
            tiempoAturdido = 0.0f;
            estadoActual = EstadoRobot::PATRULLA;
            zonaObjetivo = SIN_ZONA;
            zonaSiguiente = SIN_ZONA;
            tieneMeta = false;
            }
            return;
        }
        if(!tieneMeta){
            return;
        }
        float dx = metaX -x;
        float dy = metaY -y;
        float distancia = std::sqrt(dx * dx + dy * dy);
        float paso = velocidadActual() *deltaTime;

        if(distancia <= paso || distancia < 0.00f){
            x = metaX;
            y = metaY;
            tieneMeta = false;
        }else{
            x += (dx / distancia) * paso;
            y += (dx / distancia) * paso;
        }
        
    } 

    //cambia a perseccucion, no entra en zona 0 porque es refugio
    void perseguir(int nuevaZonaObjetivo){
        if(estadoActual == EstadoRobot::ATURDIDO || nuevaZonaObjetivo <= 0){
            return;   
        }
        zonaObjetivo = nuevaZonaObjetivo;
        estadoActual = EstadoRobot::PERSECUCION;
    }

    void volverAPatrullar(){
        if(estadoActual == EstadoRobot::ATURDIDO){
            return;
        }
        estadoActual = EstadoRobot::PATRULLA;
        zonaObjetivo = SIN_ZONA;
        zonaSiguiente = SIN_ZONA;
        tieneMeta= false;
    }

    void aturdir(float segundos = TIEMPO_ATURDIDO){
        if(segundos<=0.0f){
            return;
        }
        estadoActual = EstadoRobot::ATURDIDO;
        if(segundos > tiempoAturdido){
            tiempoAturdido = segundos;
        }
        zonaObjetivo = SIN_ZONA;
        tieneMeta = false;
    }

    int siguienteZonaAPatrullar(){
        if(patrulla.empty()){
            return zonaAct;
        }
        int siguiente = patrulla.front();
        patrulla.pop();
        patrulla.push(siguiente);

        if(siguiente == zonaAct && patrulla.size() > 1){
            siguiente = patrulla.front();
            patrulla.pop();
            patrulla.push(siguiente);
        }
        return siguiente;
    }

    //fija la ruta que sigue el robot
    void establecerMeta(float mx, float my, int proxZona){
        metaX = mx;
        metaY = my;
        zonaSiguiente = proxZona;
        tieneMeta = true;
    }

    bool llegoAMeta(float tolerancia = 4.0f) const{
        if(!tieneMeta){
            return true;
        }
        float dx = metaX -x;
        float dy = metaY -y;
        return std::sqrt(dx * dx + dy * dy) <= tolerancia;
    }

    int obtenerId() const { return idRobot;}
    EstadoRobot obtenerEstado() const { return estadoActual;}
    float obtenerTiempoAturdido() const { return tiempoAturdido;}
    int obtenerZonaObjetivo() const { return zonaObjetivo;}
    int obtenerZonaSiguiente() const { return zonaSiguiente;}

    float velocidadActual() const{
        if(estadoActual == EstadoRobot::ATURDIDO){
            return 0.0f;
        }
        if(estadoActual == EstadoRobot::PERSECUCION){
            return VELOCIDAD_ROBOT_PERSECUCION;
        }
        return VELOCIDAD_ROBOT_PATRULLA;
    }

    bool estaActivo() const{
        return estadoActual != EstadoRobot::ATURDIDO;
    }
};