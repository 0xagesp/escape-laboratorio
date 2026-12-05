#pragma once //para evitar errores de redifinicion cuando varios archivos incluyan juego.h
#include <algorithm> //para std::max calcular altura del avl
#include <cstddef> //para std::size_t
#include <vector> //para regresar la lista ordenada de records
#include "Tipos.h" //enlaza con las constantes bases del juego

struct Record {
    int tiempoSegundos = 0; //
    int idPartida = 0; // sirve para identificar partidas y desempatar
    int vidaRestante = 0; //
    //inicializados en 0 para no tener valores basura

    //sobrecarga de constructores por defecto y con parametros
    Record() = default;
    Record(int tiempo, int partida, int vida){
        tiempoSegundos = tiempo;
        idPartida = partida;
        vidaRestante = vida;
    }

    bool operator<(const Record& otro) const{
        if ( tiempoSegundos != otro.tiempoSegundos) {
            return tiempoSegundos < otro.tiempoSegundos;
        } 
        return idPartida < otro.idPartida;
    }//le eneseña al avl como ordenar, va primero ewl menor tiempo, si dos partidas duran lo mismo
    //se desempata por menor idpartida asi no se pierde nada

    bool operator==(const Record& otro) const {
        return tiempoSegundos == otro.tiempoSegundos && idPartida == otro.idPartida;
    }//considera duplicados dos records con mismo tiempo y mismo idpartida
};

struct NodoAVL {
    Record dato; //el record de esta partida
    NodoAVL* izquierdo;
    NodoAVL* derecho;//punteros a subarboles
    int altura;//distancia en niveles desde este nodo hasta su hoja mas profunda
    //se guarda dentro del nodo para que al revisar el balance tome O(1) en lugar de recorrer todo el subarbol cada vez
};

class RankingAVL {
    private: 
    NodoAVL* raiz = nullptr;
    int cantidad = 0;

    //un nodo nulo tiene altura -1, una hoja queda con altura 0;
    static int altura(NodoAVL* n) {
        if (n == nullptr) {
        return -1;
    }
    return n->altura;
    }

    static void actualizarAltura (NodoAVL* n) {
        if (n != nullptr) {
            n->altura = 1 + std::max(altura(n->izquierdo), altura(n->derecho));
        }
    }

    // Factor de balance: > 1 cargado a la izquierda, < -1 cargado a la derecha, [-1..1] balanceado
    static int factorBalance(NodoAVL* n) {
    if (n == nullptr) {
        return 0;
    }
    return altura(n->izquierdo) - altura(n->derecho);
    }

    //rotacion simple a la derecha, muy cargado hacia la izquierda
    static NodoAVL* rotacionDerecha(NodoAVL* y) {
        NodoAVL* x = y->izquierdo;
        NodoAVL* subArboltemp = x->derecho;

        //"x" sube como nueva raiz, "y" baja a su derecha
        x->derecho = y;
        y->izquierdo = subArboltemp;

        //actualiza la altura del nodo que bajo "y" y luego la nueva raiz "x"
        actualizarAltura(y);
        actualizarAltura(x);
        return x;
    }

    //totacion simple a la izquierda cuando se carga demasiado a la derecha
    static NodoAVL* rotacionIzquierda(NodoAVL* x) {
        NodoAVL* y = x->derecho;
        NodoAVL* subArbolTemp = y->izquierdo;

        //"y" sube como nueva raiz, "x" baja a su izquierda
        y->izquierdo = x;
        x->derecho = subArbolTemp;

        //actualiza la altura del nodo que bajo "x" y luego la nueva raiz "y"
        actualizarAltura(x);
        actualizarAltura(y);
        return y;
    }

    static NodoAVL* insertarRec(NodoAVL* nodo, const Record& r, bool& insertado){
        //caso base si encontramos un hueco vacio -> creamos hoja nueva con altura 0
        if (nodo == nullptr) {
            insertado = true;
            return new NodoAVL{ r, nullptr, nullptr, 0};
        }

        //si ya existe exactamente la misma clave( tiempo e idpartida) no duplicamos
        if(r == nodo->dato){
            insertado = false;
            return nodo;
        }

        //busqueda binaria usando record::operator<
        if(r < nodo->dato){
            nodo->izquierdo = insertarRec (nodo->izquierdo, r, insertado);
        }else {
            nodo->derecho = insertarRec (nodo->derecho, r, insertado);
        }

        //al terminar la recursion actualizamos altura y revisamos el balance
        actualizarAltura(nodo);
        const int balance = factorBalance(nodo);

        //caso 1 LL
        if (balance>1 && r < nodo->izquierdo->dato){
            return rotacionDerecha(nodo);
        }

        //caso 2 RR
        if (balance < -1 && nodo->derecho->dato < r) {
            return rotacionIzquierda(nodo);
        }

        //caso 3 LR rotacion doble
         if (balance > 1 && nodo->izquierdo->dato < r) {
            nodo->izquierdo = rotacionIzquierda(nodo->izquierdo);
            return rotacionDerecha(nodo);
        }

        //caso 4 RL rotacion doble 
        if (balance < -1 && r < nodo->derecho->dato) {
            nodo->derecho = rotacionDerecha(nodo->derecho);
            return rotacionIzquierda(nodo);
        }

        return nodo;

        //en rr y lr es escribe nodo->derecho-> dato < r porque en record se sobrecargo
        // < y == por lo que a < b es lo mismo que b > a
    }

    //recorrido en inorden
    static void inorden( NodoAVL* nodo, std::vector<Record>& salida) {
        if (nodo == nullptr) {
            return;
        }
        inorden(nodo->izquierdo, salida);
        salida.push_back(nodo->dato);
        inorden(nodo->derecho, salida);
    }

    //postorden, borra primero los hijos y al final el padre
    static void liberar(NodoAVL* nodo) {
        if (nodo == nullptr) {
            return;
        }
        liberar(nodo->izquierdo);
        liberar(nodo->derecho);
        delete nodo;
    }

    public:
    RankingAVL() = default;
    ~RankingAVL(){
        limpiar();
    } //libera toda la memoria dinamica al destruirse


    //prohibe copiar el arbol para evitar doble delete sobre los mismos punteros
    RankingAVL(const RankingAVL&) = delete; 
    RankingAVL& operator= (const RankingAVL&) = delete;

    void insertar(const Record& r){
        bool insertado = false;
        raiz = insertarRec(raiz, r, insertado);
        if(insertado) {
            ++cantidad;
        }
    }

    void limpiar(){
        liberar(raiz);
        raiz = nullptr;
        cantidad = 0;
    }

    std::vector<Record> enOrden() const{
        std::vector <Record> salida;
        salida.reserve(static_cast<std::size_t>(cantidad));
        inorden(raiz, salida);
        return salida;
    }

    int tamano() const { return cantidad;}
    
    
};