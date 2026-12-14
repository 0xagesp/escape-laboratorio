#include "SistemaSeguridad.h"
#include "Robot.h"
#include "Entidad.h"
#include "Laboratorio.h"
#include <cmath> //Para utilizar Raiz Cuadrada

float SisSeg::dEucl(float xa, float ya, float xb, float yb) const{ //Retorna la d
    return sqrt((pow((xa-xb),2))+(pow((ya-yb),2)));
}

int SisSeg::sRobot(float x, float y)const{ //Search Robot: Regresa el indice del 
//robot mas cercano a la zona de la alerta (recibe x y y de su posicion)
    int bestIn = -1; //Indice del robot mas cercano (inicia en -1, retornando un valor no valido
    //de indice para señalar que no hay robots disponibles)
    float bestD = 0.0f;//Mejor distancia: sirve para comparar las distancias entre robots
    bool asignado = false; //Hay robot asignado?: ya tenemos candidato a robot mas cercano? 

    for(size_t i = 0; i < robots.size(); i++){ 
        Robot *r = robots[i];

        if(r != nullptr && r->obtenerEstado() != EstadoRobot::ATURDIDO){//Osea, si el robot existe
            //y no esta aturdido, comienza la comparacion 

            float dist = dEucl(r->obtenerX(), r->obtenerY(), x, y); //Obtenemos la distancia entre el
            //robot y el lugar de la alerta

            if(!asignado|| dist < bestD){ //Si no hay candidato O la distancia
                //actual calculada es menor que la del mejor candidato, selecciono
                //este robot como el mejor candidato
                bestD = dist;
                bestIn = static_cast<int>(i); //CONVERSION DE ENTERO A SIZE_T (INDICE - UNSIGNED)
                asignado = true; 
            }
        }
    }

    return bestIn;

}

SisSeg::SisSeg(const lab *mP) : mapa(mP){} //Constructor con Parametro

void SisSeg::inRobot(Robot *r){ robots.push_back(r); } //Insertar al robot en el monticulo

void SisSeg::setMap(const lab *mP){ mapa = mP; } //Asignar la copia del mapa

void SisSeg::report(const Alerta &alerta){ heap.insert(alerta); ultimaAlerta=alerta.motivo; } //Reportar una alerta (Agregarla al heap)

void SisSeg::reportP(float x, float y, float t){ //Insertar el avistamiento del 
    //Jugador como Alerta de Maxima Prioridad
    int z = SIN_ZONA;
    if(mapa != nullptr) z = mapa->zona(x, y);

    Alerta a(1, t, z, "Jugador ha sido descubierto..."); heap.insert(a); ultimaAlerta= a.motivo;
}


bool SisSeg::rVsP(const Entidad &p){ //Robot vs Jugador: Revisa si Robot y Jugador colisionan
    for(size_t i = 0; i < robots.size(); i++){ //Esta funcion revisa CADA UNO DE LOS ROBOTS, cada frame
        Robot *r = robots[i];

        if(r != nullptr && r->obtenerEstado() != EstadoRobot::ATURDIDO){
            if(r->colisionaC(p)) return true;
        }
    }

    return false;

}

void SisSeg::actualizar(float deltaTime){ //Actualizar el estado de los robots y las alertas
    for(size_t i = 0; i < robots.size(); i++){
        if(robots[i] != nullptr) robots[i]->act(deltaTime);
    }

    while(!heap.vacio()){
        const Alerta &urg = heap.sTop();

        //Posicion de la Alerta en el mapa
        float tX = 0.0f;
        float tY = 0.0f;
        bool tieneDestino = false;

        if (mapa != nullptr && urg.zoneId != SIN_ZONA){
                const auto& habitaciones = mapa->obtenerHabitaciones();
            for (size_t j = 0; j < habitaciones.size(); j++){
                if(habitaciones[j].id == urg.zoneId){
                    tX = habitaciones[j].rectangulo.centroX();
                    tY = habitaciones[j].rectangulo.centroY();
                    tieneDestino = true;
                    break;
                }
            }
        }

        if(tieneDestino){
            int indice = sRobot(tX, tY);
            if(indice == -1) break;

            robots[static_cast<size_t>(indice)]->perseguir(urg.zoneId);
            heap.pop();
        }else{
            heap.pop();
        }
    };

}


int SisSeg::stunRobot(float pX, float pY){ //ATURDIR A LOS ROBOTS: Recibe la posicion x,y 
    //del jugador (Player x, player y), retorna el numero de robots aturdidos

    int stun = 0; //Numero de robots aturdidos

    for(size_t i = 0; i < robots.size(); i++){
        Robot *r = robots[i];

        if(r != nullptr){
            float dist = dEucl(r->obtenerX(), r->obtenerY(), pX, pY);
            if(dist <= rEMP){
                r->aturdir(5.0f);
                stun++;
            }
        }
    }

    return stun;
}

bool SisSeg::alStandby() const{
    return !heap.vacio();
}
void SisSeg::cleanAl(){ //Elimina todas las Alertas
    heap.clean();
    ultimaAlerta = "Sin alertas";
}
void SisSeg::limpiarRobots(){
    robots.clear();
}
std::string SisSeg::ultimaAlertaTexto()const{
    return ultimaAlerta;
}

