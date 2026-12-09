#pragma once //para evitar errores de redefinicion cuando varios archivos incluyan juego.h
#include <algorithm> //para std::max calcular altura del avl
#include <cstddef> //para std::size_t
#include <vector> //para regresar la lista orden
#include <filesystem> // para crear la carpeta datos/ automaticamente
#include <fstream> //std::ifstream para leer y std::ofstream para escribir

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
    }//le enseña al avl como ordenar, va primero el menor tiempo, si dos partidas duran lo mismo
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
    NodoAVL* raiz = nullptr; //puntero al nodo inicial del arbol
    int cantidad = 0; //contador de records para que tamaño sea O(1)

    //los metodos auxilairaes son static porque no usan this->raiz, operan sobre NodoAVL*
    //un nodo nulo tiene altura -1, una hoja queda con altura 0;
    static int altura(NodoAVL* n) {
        if (n == nullptr) {
        return -1;
    }
    return n->altura;
    }

    //recalcula la altura de un nodo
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

    //rotacion simple a la izquierda cuando se carga demasiado a la derecha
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

        //busqueda binaria usando record::operator< baja a la izquierda, sino a la derecha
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

        //caso 3 LR rotacion doble zig-zag izquierda-derecha → rota el hijo izquierdo a la izquierda 
        //(lo convierte en LL) y luego el nodo a la derecha.
         if (balance > 1 && nodo->izquierdo->dato < r) {
            nodo->izquierdo = rotacionIzquierda(nodo->izquierdo);
            return rotacionDerecha(nodo);
        }

        //caso 4 RL rotacion doble rota el hijo derecho a la derecha 
        //(lo convierte en RR) y luego el nodo a la izquierda.
        if (balance < -1 && r < nodo->derecho->dato) {
            nodo->derecho = rotacionDerecha(nodo->derecho);
            return rotacionIzquierda(nodo);
        }

        return nodo;

        //en rr y lr es escribe nodo->derecho-> dato < r porque en record se sobrecargo
        // < y == por lo que a < b es lo mismo que b > a
    }

    //recorrido en inorden
    // extrae los records ordenados en 0(n), recibe salida por referencia para no copia en cada llamada recursiva
    static void inorden( NodoAVL* nodo, std::vector<Record>& salida) {
        if (nodo == nullptr) {
            return;
        }
        inorden(nodo->izquierdo, salida);
        salida.push_back(nodo->dato);
        inorden(nodo->derecho, salida);
    }

    //postorden, borra primero los hijos y al final el padre obligatoriamente postorden porque si hicieras delete nodo antes de visitar sus hijos,
    // perderías los punteros izquierdo/derecho y provocarías fugas de memoria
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

    //punto de entrada seguro, llama a insertarRec usa bool insertado para solo sumar cantidad si realmente se creó un nodo nuevo
    void insertar(const Record& r){
        bool insertado = false;
        raiz = insertarRec(raiz, r, insertado);
        if(insertado) {
            ++cantidad;
        }
    }

    //libera todos los nodos y reinicia la raiz y cantidad
    void limpiar(){
        liberar(raiz);
        raiz = nullptr;
        cantidad = 0;
    }

    //crea el vector salida, aparta espacio con reserve y lo llena en iordedn
    std::vector<Record> enOrden() const{
        std::vector <Record> salida;
        salida.reserve(static_cast<std::size_t>(cantidad));
        inorden(raiz, salida);
        return salida;
    }

    int tamano() const { return cantidad;} //para devolver cantidad en 0(1) sin recorrer el arbol
    
    
};


struct RegistroRecordBinario {
    int tiempoSegundos;
    int idPartida;
    int vidaRestante;
};//struct de tamaño fijo 3 int 12 bytes, sin punteros ni string para no guardar direcciones de memoria temporales


class GestorArchivos{
    public:
    static std::vector<std::string> cargarAyuda(const std::string&ruta){
        std::ifstream archivo(ruta); //abre assets/ayuda.txt en modo lectura de texto
        if (!archivo.is_open()){ //verifica si el archivo existey abrio
            return {}; //si no devuelve un vector vacio
        }

        std::vector<std::string> lineas;
        std::string linea;
        while (std::getline(archivo, linea)){ //lee el texto linea por linea hasta el final
            if(!linea.empty() && linea.back() == '\r' ){
                linea.pop_back();
            }
            lineas.push_back(linea);
        }
        archivo.close(); //cierra el archivo al terminar
        return lineas;
    }

    //archivo binario para escritura, guarda los records del avl en datos/record.dat
    static bool guardarRecordsBinario(const std::string &ruta, const std::vector<Record>& records){
        //detecta la carpeta padre
        std::filesystem::path rutaArchivo(ruta);
        if(rutaArchivo.has_parent_path()){
            std::filesystem::create_directories(rutaArchivo.parent_path()); 
            //si no existe la crea
        }

        //ios::binary abre en modo binario, escribe bytes crudos
        // ios::trunc sobreescribe el archivo con la lista nueva ordenada
        std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
        if(!archivo.is_open()){
            return false; //comprueba que si se pudo abrir/crear el archivo
        } 

        for(std::size_t i = 0; i<records.size(); i++){
            RegistroRecordBinario reg;
            reg.tiempoSegundos = records[i].tiempoSegundos;
            reg.idPartida = records[i].idPartida;
            reg.vidaRestante = records[i].vidaRestante;

            //escribe los bytes exactos del struct en el archivo
            archivo.write(reinterpret_cast<const char*>(&reg), sizeof(reg));
        }
        bool exito = !archivo.fail(); //revisa que la esctitura no haya fallado
        archivo.close(); //cierra archivo
        return exito; //regresa si todo salio bien
    }
    //reinterpret_cast<const char*>(&reg) y sizeof(reg) le dicen a write()/read() que tomen el struct como bytes crudos 
    //y escriban/lean exactamente su tamaño

    //archivo binario en modo lectura para recuperar los records guardados al abrir el juego
    static std::vector<Record> cargarRecordsBinario(const std::string& ruta){
        std::vector<Record> resultado;

        std::ifstream archivo(ruta, std::ios::binary); //abre datos/record.dat el lectura binaria
        if(!archivo.is_open()) {
            return resultado; //si no existe rergresa resultado vacio
        }

        RegistroRecordBinario reg;
        while(archivo.read(reinterpret_cast<char*>(&reg), sizeof(reg))){ //va leyendo bloques exactos de 12 bytes dentro de reg hasta que se acaba el archivo
            if(reg.tiempoSegundos > 0 && reg.idPartida > 0 && reg.vidaRestante >= 0){ //filtro para omitir registros corruptos
                resultado.push_back(Record(reg.tiempoSegundos, reg.idPartida, reg.vidaRestante));
            }
        }
        archivo.close(); //cierra el archivo y devuelve los records recuperados que luego se insertan en rankingAVL
        return resultado;
    }

};

//clase orquestadora central de la logica del juego, 
class Juego {
    private:
    RankingAVL rankingPartidas; //arbol AVL que mantiene ordenados los records en ram durante la sesion
    EstadoJuego estadoActual = EstadoJuego::MENU; //maquinas de estado, inicia en menu 
    float tiempoPartida = 0.0f; //segundos acumulados en la partida en curso
    int numeroPartida = 0; //contador de partidas, se usa como idpartida para desempatar
    std::string ultimoMensaje; //texto de aviso para la interfaz grafica, reemplaza cout
    std::string rutaArchivoRecords; //rutas configurables para el .dat y .txt
    std::string rutaArchivoAyuda;
    std::vector<std::string> textoAyuda; //guarda en ram las lineas leiadas de ayuda.txt
    //una sola vez al arrancar para no leer el disco 60 veces por segundo
    bool ayudaAbierta = false;//inidca si el ayuda esta abierto y pausa el juego

    void inicializarBase(){
        //1- carga las lineas del archivo de texto assets/ayuda.txt
        textoAyuda = GestorArchivos::cargarAyuda(rutaArchivoAyuda);

        //2- limpia el AVL, recupera los records gurdados en binario y los mete el ranikngAVL
        rankingPartidas.limpiar();
        numeroPartida = 0;
        std::vector<Record> cargados =
        GestorArchivos::cargarRecordsBinario(rutaArchivoRecords);
        for(size_t i = 0; i<cargados.size(); i++){
            rankingPartidas.insertar(cargados[i]);
            //guardamos el idPartida mas alto para que las nuevas partidas no repitan ID
            if(cargados[i].idPartida > numeroPartida){
                numeroPartida = cargados[i].idPartida;
            }
        }
        //el if es para que si se juega una vez 3 partidas al dia siguiente numeroPartida iniciaria en 1
        // sin esa linea, por lo que si se gana en los mismos segundos de ayer operator== los considera duplicados
        //y no guardaria el nuevo record, al guardar el id mas alto, la siguiente partida arranca en 4

        estadoActual = EstadoJuego::MENU;
        ayudaAbierta = false;
        ultimoMensaje = "Presiona ENTER para iniciar o [H] para ver la ayuda.";
    }

    public:
    //sobrecarga de consgructores, usa rutas por defecto o personalizadas
    Juego(){
        rutaArchivoRecords = "datos/records.dat";
        rutaArchivoAyuda = "assets/ayuda.txt";
        inicializarBase();
    }

    //paarametrizado, permite usar rutas distintas
    Juego(const std::string& rutaRecords, const std::string& rutaAyuda){
        rutaArchivoRecords = rutaRecords;
        rutaArchivoAyuda = rutaAyuda;
        inicializarBase();
     }

    void nuevaPartida(){
        numeroPartida++; //suma para que no haya duplicados
        tiempoPartida = 0.0f;//resetea el tiempo 
        estadoActual = EstadoJuego::JUGANDO;//cambia el estado
        ayudaAbierta = false;//cierra la ayuda
        ultimoMensaje = "Partida iniciada. Escapa antes de que agote el tiempo.";
        //faltaria que al integrar ramas, aqui se reinicia mapa, jugador, sistemas y robot
    }

    void irAlMenu(){ //devuelve el juego a EstadoJuego::Menu y cierra la ayuda
        estadoActual = EstadoJuego::MENU;
        ayudaAbierta = false;
        ultimoMensaje = "Menu Principal. Presiona ENTER para iniciar o [H] para ayuda.";

    }

    //se llama cada fotograma, si la ayuda esta abierta pausa el juego
    void actualizar(float dt, float dirX, float dirY){
        (void)dirX; //temporales hasta conectar moviminetos del jugador
        (void)dirY;

        if(estadoActual != EstadoJuego::JUGANDO || ayudaAbierta || dt <= 0.0f){
            return; // //si estas en menu, en fin de partida o se abrio la ayuda, se logra una pausa sin congelar la pantalla
        }

        tiempoPartida += dt;//los segundos exactos del fotograma anterior,
        //al suma cada parte sube exactamente a 1 por lo que no importa si corre a 60 o 30 fps
        //como solo suma cuando estadoActual == jugando y ayudaabierta false, es un cronometo en tiempo real
        //que se pausa automaticamente

        //condicion de derrota por tiempo agotado
        if(tiempoPartida >= TIEMPO_LIMITE){
            estadoActual = EstadoJuego::DERROTA;
            ultimoMensaje = "DERROTA: Se agoto el tiempo limite.";
        }
    }

    //insertar el tiempo ganador en el rankingAVL y lo guarda en records.dat
    void registrarVictoria(int vidaFinal){
        if(estadoActual != EstadoJuego::JUGANDO){ //valiacion para evitar rgistrar dos veces la misma victoria en cuadros seguidos
            return;
        }
        estadoActual = EstadoJuego::VICTORIA;//cambia el estado

        int segundosEscape = static_cast<int>(tiempoPartida);
        if(segundosEscape < 1){
            segundosEscape = 1;
        }//convierte el tiempo a segundos enteros, minimo 1 para cumplir > 0 del archivo binario

        rankingPartidas.insertar(Record(segundosEscape, numeroPartida, vidaFinal));
        GestorArchivos::guardarRecordsBinario(rutaArchivoRecords, rankingPartidas.enOrden());
        ultimoMensaje = "VICTORIA: Escapaste en " + std::to_string(segundosEscape) + " s.";
        //inserta el  nuevo record en el arbol y guarda inmediatamente la lista ordenada en records.dat
        //para que el record persista aunque se cierre la ventana de golpe
    }

    //control de la ayuda[H]
    void alternarAyuda() { ayudaAbierta = !ayudaAbierta;} //invierte ayudaAbierta al presionar H
    void cerrarAyuda() { ayudaAbierta = false;} 
    bool ayudaVisible() const { return ayudaAbierta;}
    const std::vector<std::string>& lineasAyuda() const { return textoAyuda;}

    //consultas const para la capa grafica
    EstadoJuego estado() const { return estadoActual;}
    const RankingAVL& ranking() const { return rankingPartidas;}
    const std::string& mensaje() const { return ultimoMensaje;}
    //devulven const & y llevan const al final para seguridad, la capa grafica puede leer datos, pero no modificarlos
    //es mas eficieente al regresar una referencia evita copiar el vector o el string 60 veces por segundo
    float tiempoTranscurrido() const { return tiempoPartida;}
    float tiempoRestante() const {
        float restante = TIEMPO_LIMITE-tiempoPartida;
        if(restante < 0.0f){
            return 0.0f;
        }
        return restante;
    }//calcula tiempo restante para nunca mostrar segundos negativos
    
    
};