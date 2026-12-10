#include "Jugador.h"
Jugador::Jugador(float px, float py, int zona): Entidad(px, py, RADIO_JUGADOR, zona),
vidas(VIDA_MAXIMA), invulnerable(false),
tiempoInvulnerable(0.0f){
    }
     void Jugador::act(float deltaTime){
        if(invulnerable){
            tiempoInvulnerable-=deltaTime;
            if(tiempoInvulnerable<= 0.0f){
                invulnerable=false;
                tiempoInvulnerable=0.0f;
            }
        }
     }
     void Jugador::intentarMover(float dx, float dy, float deltaTime){
            x+= dx*VELOCIDAD_JUGADOR*deltaTime;
            y+= dy*VELOCIDAD_JUGADOR*deltaTime;
     }
     void Jugador::recibirDanio(){
        if(!invulnerable&&vidas>0){
            vidas--;
            invulnerable=true;
            tiempoInvulnerable=1.5f;
        }
     }
     void Jugador::curar(){
        if(vidas<VIDA_MAXIMA){
            vidas++;
        }
     }
     int Jugador::obtenerVidas()const{
        return vidas;
     }
     bool Jugador::estaInvulnerable()const{
        return invulnerable;
     }
