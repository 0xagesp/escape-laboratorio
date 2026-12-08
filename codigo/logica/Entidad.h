#pragma once
#include <cmath>

class Entidad{
    protected:
    float x, y, radio;
    int zonaAct;
    public:
    Entidad(float px, float py, float r, int zona): x(px), y(py), radio(r), zonaAct(zona){
    }
    virtual ~Entidad()= default;
    virtual void act(float deltaTime)=0;
    bool colisionaC(const Entidad& otra)const{
          float dx = x - otra.x;
          float dy = y - otra.y;
          float distancia = std::sqrt(dx * dx + dy * dy);
          return distancia <= radio + otra.radio;
    }
     float obtenerX() const { return x; }
     float obtenerY() const { return y; }
     float obtenerRadio() const { return radio; }
     int obtenerZona() const { return zonaAct; }

     void establecerPosicion(float px, float py) {
        x = px;
        y = py;
     }

     void establecerZona(int zona) {
        zonaAct = zona;
     }

};