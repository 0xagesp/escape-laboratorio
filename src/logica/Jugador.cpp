#include "Jugador.h"
Jugador::Jugador(float px, float py, int zona): Entidad(px, py, RADIO_JUGADOR, zona),
vidas(VIDA_MAXIMA), invulnerable(false),
tiempoInvulnerable(0.0f){
    
}