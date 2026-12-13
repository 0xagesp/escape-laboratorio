#include "Robot.h"

#include <cmath>
#include <cstddef>

Robot::Robot(int id, float px, float py, const std::vector<int>& rutaPatrulla)
    : Entidad(px, py, RADIO_ROBOT, 1),
      idRobot(id),
      estadoActual(EstadoRobot::PATRULLA),
      tiempoAturdido(0.0f),
      zonaObjetivo(SIN_ZONA),
      zonaSiguiente(SIN_ZONA),
      metaX(px),
      metaY(py),
      tieneMeta(false),
      rutaNormal(rutaPatrulla) {
    // carga entidad con valores por defecto y llama a reiniciar
    reiniciar(px, py);
}

void Robot::reiniciar(float px, float py) {
    while (!patrulla.empty()) {
        patrulla.pop();
    }
    for (std::size_t i = 0; i < rutaNormal.size(); i++) {
        patrulla.push(rutaNormal[i]);
    } // vacia la cola con el while y la vuelve a llenar desde rutaNormal

    if (!rutaNormal.empty()) {
        zonaAct = rutaNormal[0]; // rota el cuarto inicial al final para avanzar al segundo
        int frente = patrulla.front();
        patrulla.pop();
        patrulla.push(frente);
    } else {
        zonaAct = 1;
    } // manda el primer cuarto al final para no repetir cuartos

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
} // deja todo en default y elimina cualquier ruta anterior

void Robot::act(float deltaTime) {
    if (deltaTime <= 0.0f) {
        return;
    } // si el juego esta pausado o es invalido nunca hace nada

    // si esta aturdido se pausa y descuenta el tiempo
    if (estadoActual == EstadoRobot::ATURDIDO) {
        tiempoAturdido -= deltaTime;
        if (tiempoAturdido <= 0.0f) {
            tiempoAturdido = 0.0f;
            estadoActual = EstadoRobot::PATRULLA;
            zonaObjetivo = SIN_ZONA;
            zonaSiguiente = SIN_ZONA;
            tieneMeta = false;
        } // despierta lo pasa a patrulla y limpia zonas y metas para pedir una nueva ruta
        return; // para que no avance si sigue aturdido
    }

    if (!tieneMeta) { // si no tiene meta se queda quieto
        return;
    }

    float dx = metaX - x;
    float dy = metaY - y;
    float distancia = std::sqrt(dx * dx + dy * dy);
    float paso = velocidadActual() * deltaTime;
    // calcula cuanto falta y cuanto se tiene que mover y se multiplica por deltaTime para una velocidad constante

    if (distancia <= paso || distancia < 0.001f) {
        x = metaX;
        y = metaY;
        tieneMeta = false; // si ya esta a menos de un paso se le dice que ya llego para que no se pase
    } else {
        x += (dx / distancia) * paso;
        y += (dy / distancia) * paso;
    } // dividirlo asi convierte el vector en 1 y no en fraccion para saber la direccion exacta
}

void Robot::perseguir(int nuevaZonaObjetivo) {
    if (estadoActual == EstadoRobot::ATURDIDO || nuevaZonaObjetivo <= 0) {
        return; // si esta aturdido no despierta antes aunque salte alerta
    }
    zonaObjetivo = nuevaZonaObjetivo;
    estadoActual = EstadoRobot::PERSECUCION;
} // cambia estado a persecucion y guarda el objetivo

void Robot::volverAPatrullar() {
    if (estadoActual == EstadoRobot::ATURDIDO) {
        return;
    }
    estadoActual = EstadoRobot::PATRULLA;
    zonaObjetivo = SIN_ZONA;
    zonaSiguiente = SIN_ZONA;
    tieneMeta = false;
} // reinicia el objetivo y meta para pedir nueva ruta de patrulla a su cola

void Robot::aturdir(float segundos) {
    if (segundos <= 0.0f) {
        return; // proteccion ignora valores invalidos
    }
    estadoActual = EstadoRobot::ATURDIDO; // cambia el estado del robot
    if (segundos > tiempoAturdido) {
        tiempoAturdido = segundos;
    } // un if por si recibe otra descarga no quitar tiempo que ya tenia
    zonaObjetivo = SIN_ZONA;
    tieneMeta = false; // le borra la memoria de hacia donde iba para empezar de 0 su patrulla
}

int Robot::siguienteZonaAPatrullar() {
    if (patrulla.empty()) {
        return zonaAct; // candado por si la cola esta vacia
    }
    int siguiente = patrulla.front();
    patrulla.pop();
    patrulla.push(siguiente);
    // asignamos a siguiente el frente de la cola, lo sacamos y lo mandamos hasta atras, bucle infinito

    if (siguiente == zonaAct && patrulla.size() > 1) {
        siguiente = patrulla.front();
        patrulla.pop();
        patrulla.push(siguiente); // si persigue y termina en un cuarto que debia patrullar le da otra vuelta a la cola
    }
    return siguiente;
}

void Robot::establecerMeta(float mx, float my, int proxZona) {
    metaX = mx;
    metaY = my;
    zonaSiguiente = proxZona;
    tieneMeta = true; // true para que act lo mueva
}

bool Robot::llegoAMeta(float tolerancia) const {
    if (!tieneMeta) {
        return true; // por si ya llego a su destino
    }
    float dx = metaX - x;
    float dy = metaY - y;
    return std::sqrt(dx * dx + dy * dy) <= tolerancia;
    // se usa margen de 4 en lugar de 0 porque es float
}

int Robot::obtenerId() const {
    return idRobot;
}

EstadoRobot Robot::obtenerEstado() const {
    return estadoActual;
}

float Robot::obtenerTiempoAturdido() const {
    return tiempoAturdido;
}

int Robot::obtenerZonaObjetivo() const {
    return zonaObjetivo;
}

int Robot::obtenerZonaSiguiente() const {
    return zonaSiguiente;
}

float Robot::velocidadActual() const {
    if (estadoActual == EstadoRobot::ATURDIDO) {
        return 0.0f; // candado por si esta aturdido
    }
    if (estadoActual == EstadoRobot::PERSECUCION) {
        return VELOCIDAD_ROBOT_PERSECUCION;
    }
    return VELOCIDAD_ROBOT_PATRULLA;
}

bool Robot::estaActivo() const {
    return estadoActual != EstadoRobot::ATURDIDO;
}