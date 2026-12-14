#pragma once //para evitar errores de redefinicion cuando varios archivos incluyan juego.h
#include <algorithm> //para std::max calcular altura del avl
#include <cstddef> //para std::size_t
#include <vector> //para regresar la lista orden
#include <filesystem> // para crear la carpeta datos/ automaticamente
#include <fstream> //std::ifstream para leer y std::ofstream para escribir
#include <cmath>

#include "Tipos.h" //enlaza con las constantes bases del juego
#include "Laboratorio.h"
#include "Jugador.h"
#include "ObjetosEnZonas.h"
#include "PanelSistemas.h"
#include "Robot.h"
#include "SistemaSeguridad.h"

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

    //modulos integrados de los 4 integrantes
    lab mapa;
    Jugador jugador{112.0f, 96.0f, 0};
    ObjetosEnZonas objetosZona;
    PanelSistemas sistemas;
    std::vector<Robot> robots;
    SisSeg seguridad;

    // consumibles y temporizadores auxiliares
    int kitsMedicos = 1;
    int cargasEmp = 2;
    float tiempoOndaEmp = 0.0f;
    float enfriamientoCamara = 0.0f;
    float enfriamientoAvistamiento = 0.0f;
    std::vector<int> rutaSugerida;
    std::string objetivoActual = "Repara los 3 sistemas";
    int zonasAlcanzables = 0;
    int destinoPatrulla[3] = {SIN_ZONA, SIN_ZONA, SIN_ZONA};

    std::string nombreAcceso(TipoAcceso tipo) const {
        if (tipo == TipoAcceso::TARJETA_AZUL) return "Tarjeta Azul";
        if (tipo == TipoAcceso::TARJETA_ROJA) return "Tarjeta Roja";
        if (tipo == TipoAcceso::HERRAMIENTA) return "Herramienta";
        if (tipo == TipoAcceso::ENERGIA) return "Celda de Energia";
        if (tipo == TipoAcceso::SALIDA) return "Protocolo de Salida";
        return "Libre";
    }

    bool centroHabitacion(int idZona, float& cx, float& cy) const {
        const std::vector<Habitacion>& habs = mapa.obtenerHabitaciones();
        for (std::size_t i = 0; i < habs.size(); i++) {
            if (habs[i].id == idZona) {
                cx = habs[i].rectangulo.centroX();
                cy = habs[i].rectangulo.centroY();
                return true;
            }
        }
        return false;
    }

    //guia para el robot entre dos habitaciones
    void dirigirRobotAHabitacion(Robot& r, int zonaActual, int zonaDestino) {
        if (zonaActual == 4 && zonaDestino == 7) {
            if (r.obtenerX() < 584.0f) {
                if (std::fabs(r.obtenerY() - 272.0f) > 8.0f) {
                    r.establecerMeta(r.obtenerX(), 272.0f, 7);
                } else {
                    r.establecerMeta(592.0f, 272.0f, 7);
                }
                return;
            }
            if (r.obtenerY() < 440.0f) {
                r.establecerMeta(592.0f, 448.0f, 7);
                return;
            }
            r.establecerMeta(688.0f, 448.0f, 7);
            return;
        }
        if (zonaActual == 7 && zonaDestino == 4) {
            if (r.obtenerX() > 600.0f) {
                if (std::fabs(r.obtenerY() - 448.0f) > 8.0f) {
                    r.establecerMeta(r.obtenerX(), 448.0f, 4);
                } else {
                    r.establecerMeta(592.0f, 448.0f, 4);
                }
                return;
            }
            if (r.obtenerY() > 280.0f) {
                r.establecerMeta(592.0f, 272.0f, 4);
                return;
            }
            r.establecerMeta(496.0f, 272.0f, 4);
            return;
        }

        //busca el centro de la puerta para no atravesar paredes
        const std::vector<PuertaH>& puertas = mapa.obtenerPuertas();
        for (std::size_t i = 0; i < puertas.size(); i++) {
            bool conecta = (puertas[i].HabA == zonaActual && puertas[i].HabB == zonaDestino) ||
                           (puertas[i].HabA == zonaDestino && puertas[i].HabB == zonaActual);
            if (conecta) {
                float px = puertas[i].rectangulo.centroX();
                float py = puertas[i].rectangulo.centroY();
                float cx = 0.0f;
                float cy = 0.0f;
                centroHabitacion(zonaDestino, cx, cy);

                if (puertas[i].rectangulo.alto > puertas[i].rectangulo.ancho) {
                    // pasillo vertical: primero alinea en X, luego cruza vertical
                    if (std::fabs(r.obtenerX() - px) > 6.0f) {
                        r.establecerMeta(px, r.obtenerY(), zonaDestino);
                    } else {
                        r.establecerMeta(px, cy, zonaDestino);
                    }
                } else {
                    // pasillo horizontal: primero alinea en Y, luego cruza horizontal
                    if (std::fabs(r.obtenerY() - py) > 6.0f) {
                        r.establecerMeta(r.obtenerX(), py, zonaDestino);
                    } else {
                        r.establecerMeta(cx, py, zonaDestino);
                    }
                }
                return;
            }
        }

        float cx = 0.0f;
        float cy = 0.0f;
        if (centroHabitacion(zonaDestino, cx, cy)) {
            r.establecerMeta(cx, cy, zonaDestino);
        }
    }

    // calcula ruta Dijkstra hacia el siguiente objetivo y cuenta zonas alcanzables con DFS
    void actualizarObjetivoYRuta() {
        int zJug = jugador.obtenerZona();
        if (zJug < 0 || zJug >= NUM_ZONAS) {
            zJug = 0;
        }

        // uso real de DFS para saber cuantas zonas estan abiertas desde aqui
        std::vector<bool> alc = mapa.DFSalcanzable(zJug);
        zonasAlcanzables = 0;
        for (std::size_t i = 0; i < alc.size(); i++) {
            if (alc[i]) {
                zonasAlcanzables++;
            }
        }

        int metaZona = 4;
        if (!sistemas.servidoresReparados()) {
            metaZona = 4;
            objetivoActual = "Repara Servidores (Z4) [F]";
        } else if (!sistemas.ventilacionReparada()) {
            metaZona = 5;
            objetivoActual = "Repara Ventilacion (Z5) [F]";
        } else if (!sistemas.generadorRepearado()) {
            if (alc[8]) {
                metaZona = 8;
                objetivoActual = "Repara Generador (Z8) [F]";
            } else if (jugador.obtenerInventario().tiene(TipoAcceso::TARJETA_AZUL)) {
                metaZona = 7;
                objetivoActual = "Abre puerta Z7->Z8 con [F]";
            } else {
                metaZona = 1;
                objetivoActual = "Busca Tarjeta Azul (Z1/Z2)";
            }
        } else if (!sistemas.protocoloActivado()) {
            if (jugador.obtenerInventario().tiene(TipoAcceso::SALIDA)) {
                metaZona = 7;
                objetivoActual = "Activa Protocolo en Z7 [F]";
            } else if (alc[2]) {
                metaZona = 2;
                objetivoActual = "Toma Codigo en Lab 2 (Z2)";
            } else {
                metaZona = 1;
                objetivoActual = "Abre Lab 2 (Tarjeta Azul)";
            }
        } else {
            metaZona = 9;
            objetivoActual = "Escapa al Hangar (Z9)!";
        }

        rutaSugerida = mapa.Dijkstraruta(zJug, metaZona);
    }

    // mueve cada robot por BFS (patrulla/alerta) o persecucion directa si esta en tu mismo cuarto
    void actualizarNavegacionRobots() {
        int zJug = jugador.obtenerZona();
        float jx = jugador.obtenerX();
        float jy = jugador.obtenerY();

        for (std::size_t i = 0; i < robots.size(); i++) {
            Robot& r = robots[i];
            int zDetectada = mapa.zona(r.obtenerX(), r.obtenerY());
            if (zDetectada != SIN_ZONA) {
                r.establecerZona(zDetectada);
            }

            if (!r.estaActivo()) {
                continue;
            }

            // si el jugador salio de Criogenia (Z0) y esta en el mismo cuarto o muy cerca, persigue directo
            if (zJug > 0) {
                float dx = jx - r.obtenerX();
                float dy = jy - r.obtenerY();
                float dist = std::sqrt(dx * dx + dy * dy);
                if (r.obtenerZona() == zJug || dist < 55.0f) {
                    if (enfriamientoAvistamiento <= 0.0f) {
                        seguridad.reportP(jx, jy, tiempoPartida);
                        enfriamientoAvistamiento = 2.0f;
                    }
                    r.perseguir(zJug);
                    if (r.obtenerZona() == zJug) {
                        r.establecerMeta(jx, jy, zJug);
                        continue;
                    }
                }
            }

            if (r.obtenerEstado() == EstadoRobot::PERSECUCION) {
                int zObj = r.obtenerZonaObjetivo();
                if (zObj <= 0) {
                    r.volverAPatrullar();
                } else if (r.llegoAMeta()) {
                    if (r.obtenerZona() == zObj) {
                        r.volverAPatrullar();
                    } else {
                        std::vector<int> ruta = mapa.BFSruta(r.obtenerZona(), zObj);
                        if (ruta.size() >= 2 && ruta[1] != 0) {
                            dirigirRobotAHabitacion(r, r.obtenerZona(), ruta[1]);
                        } else {
                            r.volverAPatrullar();
                        }
                    }
                }
            } else if (r.obtenerEstado() == EstadoRobot::PATRULLA) {
                if (i < 3) {
                    if (destinoPatrulla[i] == SIN_ZONA || destinoPatrulla[i] == r.obtenerZona()) {
                        destinoPatrulla[i] = r.siguienteZonaAPatrullar();
                    }
                    if (r.llegoAMeta()) {
                        std::vector<int> ruta = mapa.BFSruta(r.obtenerZona(), destinoPatrulla[i]);
                        if (ruta.size() >= 2 && ruta[1] != 0) {
                            dirigirRobotAHabitacion(r, r.obtenerZona(), ruta[1]);
                        } else {
                            destinoPatrulla[i] = SIN_ZONA;
                        }
                    }
                }
            }
        }
    }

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
        kitsMedicos = 1;
        cargasEmp = 2;
        tiempoOndaEmp = 0.0f;
        enfriamientoCamara = 0.0f;
        enfriamientoAvistamiento = 0.0f;

        mapa.cargarmapa();
        mapa.construirGrafo();

        float inicioX = 112.0f;
        float inicioY = 96.0f;
        centroHabitacion(0, inicioX, inicioY);
        jugador = Jugador(inicioX, inicioY, 0);

        sistemas = PanelSistemas();

        //coloca objetos clave y consumibles dentro de las habitaciones de Oscar
        objetosZona.limpiar();
        objetosZona.agregarObjeto(Objeto(304.f, 96.f, 1, "Tarjeta Azul", TipoAcceso::TARJETA_AZUL));
        objetosZona.agregarObjeto(Objeto(456.f, 82.f, 2, "Tarjeta Azul", TipoAcceso::TARJETA_AZUL));
        objetosZona.agregarObjeto(Objeto(536.f, 82.f, 2, "Tarjeta Roja", TipoAcceso::TARJETA_ROJA));
        objetosZona.agregarObjeto(Objeto(496.f, 118.f, 2, "Codigo de Salida", TipoAcceso::SALIDA));
        objetosZona.agregarObjeto(Objeto(268.f, 272.f, 3, "Herramienta", TipoAcceso::HERRAMIENTA));
        objetosZona.agregarObjeto(Objeto(340.f, 272.f, 3, "Kit Medico", TipoAcceso::LIBRE));
        objetosZona.agregarObjeto(Objeto(460.f, 448.f, 6, "Celda de Energia", TipoAcceso::ENERGIA));
        objetosZona.agregarObjeto(Objeto(532.f, 448.f, 6, "Carga EMP", TipoAcceso::LIBRE));

        //crea los 3 robots con rutas en cola FIFO y los conecta al SisSeg (Min-Heap)
        seguridad.cleanAl();
        seguridad.limpiarRobots();
        seguridad.setMap(&mapa);
        destinoPatrulla[0] = SIN_ZONA;
        destinoPatrulla[1] = SIN_ZONA;
        destinoPatrulla[2] = SIN_ZONA;

        robots.clear();
        robots.reserve(3);
        robots.push_back(Robot(1, 304.f, 272.f, {3, 4, 7, 3, 1}));
        robots.push_back(Robot(2, 304.f, 448.f, {5, 6, 7, 4}));
        robots.push_back(Robot(3, 688.f, 448.f, {7, 4, 3, 1, 4, 6}));
        for (std::size_t i = 0; i < robots.size(); i++) {
            seguridad.inRobot(&robots[i]);
        }

        actualizarObjetivoYRuta();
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

        if(estadoActual != EstadoJuego::JUGANDO || ayudaAbierta || dt <= 0.0f){
            return; // //si estas en menu, en fin de partida o se abrio la ayuda, se logra una pausa sin congelar la pantalla
        }

        tiempoPartida += dt;//los segundos exactos del fotograma anterior,
        //al suma cada parte sube exactamente a 1 por lo que no importa si corre a 60 o 30 fps
        //como solo suma cuando estadoActual == jugando y ayudaabierta false, es un cronometo en tiempo real
        //que se pausa automaticamente
        if (tiempoOndaEmp > 0.0f) {
            tiempoOndaEmp -= dt;
            if (tiempoOndaEmp < 0.0f) {
                tiempoOndaEmp = 0.0f;
            }
        }
        if (enfriamientoCamara > 0.0f) {
            enfriamientoCamara -= dt;
        }
        if (enfriamientoAvistamiento > 0.0f) {
            enfriamientoAvistamiento -= dt;
        }

        //movimietno del jugador con colision separada en X e Y
         if (dirX != 0.0f || dirY != 0.0f) {
            float largo = std::sqrt(dirX * dirX + dirY * dirY);
            float ndx = dirX / largo;
            float ndy = dirY / largo;
            float viejoX = jugador.obtenerX();
            float viejoY = jugador.obtenerY();
            float nuevoX = viejoX + ndx * VELOCIDAD_JUGADOR * dt;
            float nuevoY = viejoY + ndy * VELOCIDAD_JUGADOR * dt;

            float finalX = viejoX;
            float finalY = viejoY;
            if (mapa.jugadorMovimiento(nuevoX, viejoY, jugador.obtenerRadio())) {
                finalX = nuevoX;
            }
            if (mapa.jugadorMovimiento(finalX, nuevoY, jugador.obtenerRadio())) {
                finalY = nuevoY;
            }
            jugador.establecerPosicion(finalX, finalY);

            int nuevaZona = mapa.zona(finalX, finalY);
            if (nuevaZona != SIN_ZONA) {
                jugador.establecerZona(nuevaZona);
            }
        }
        jugador.act(dt);

        //camaras de seguridad para lanzar alertas
        int zJug = jugador.obtenerZona();
        const std::vector<Habitacion>& habs = mapa.obtenerHabitaciones();
        if (zJug >= 0 && zJug < static_cast<int>(habs.size())) {
            if (habs[static_cast<std::size_t>(zJug)].tieneCamara && enfriamientoCamara <= 0.0f) {
                seguridad.report(Alerta(1, tiempoPartida, zJug,
                                        "Camara detecto intruso en Z" + std::to_string(zJug)));
                enfriamientoCamara = 4.0f;
            }
        }

        //actualizacion de alertas del Mini-Heap, mueve robots y asigna BFS
        seguridad.actualizar(dt);
        actualizarNavegacionRobots();

        //colision robot con jugador
        if (seguridad.rVsP(jugador) && !jugador.estaInvulnerable()) {
            jugador.recibirDanio();
            ultimoMensaje = "Un robot te impacto! Vidas restantes: " +
                            std::to_string(jugador.obtenerVidas()) + "/" +
                            std::to_string(VIDA_MAXIMA);
            if (!jugador.estaVivo()) {
                estadoActual = EstadoJuego::DERROTA;
                ultimoMensaje = "DERROTA: Te quedaste sin vidas.";
                return;
            }
        }    
        

        //condicion de victoria 
        if (jugador.obtenerZona() == 9) {
            registrarVictoria(jugador.obtenerVidas());
            return;
        }
        
        //condicion de derrota por tiempo agotado
        if(tiempoPartida >= TIEMPO_LIMITE){
            estadoActual = EstadoJuego::DERROTA;
            ultimoMensaje = "DERROTA: Se agoto el tiempo limite.";
        }

        actualizarObjetivoYRuta();
    }

    //recoger objetos
    void accionRecoger() {
        if (estadoActual != EstadoJuego::JUGANDO || ayudaAbierta) {
            return;
        }
        std::string nombre = objetosZona.recogerCercanos(jugador);
        if (nombre.empty()) {
            ultimoMensaje = "No hay objetos cerca para recoger.";
            return;
        }
        if (nombre == "Kit Medico") {
            kitsMedicos++;
        } else if (nombre == "Carga EMP") {
            cargasEmp++;
        }
        seguridad.report(Alerta(5, tiempoPartida, jugador.obtenerZona(), "Objeto tomado: " + nombre));
        ultimoMensaje = "Recogiste: " + nombre + ".";
        actualizarObjetivoYRuta();
    }


    //abrir puertas o reparar activar
     void accionInteractuar() {
        if (estadoActual != EstadoJuego::JUGANDO || ayudaAbierta) {
            return;
        }
        float jx = jugador.obtenerX();
        float jy = jugador.obtenerY();

        //revisa si hay una puerta cerrada cerca
        int idPuerta = mapa.puertaCercana(jx, jy);
        if (idPuerta != -1) {
            const std::vector<PuertaH>& puertas = mapa.obtenerPuertas();
            for (std::size_t i = 0; i < puertas.size(); i++) {
                if (puertas[i].id == idPuerta && !puertas[i].abierta) {
                    TipoAcceso req = puertas[i].acceso;
                    if (req == TipoAcceso::SALIDA) {
                        if (sistemas.protocoloActivado()) {
                            mapa.abrirPuerta(idPuerta, TipoAcceso::SALIDA);
                            ultimoMensaje = "Puerta al Hangar abierta! Corre a Zona 9!";
                        } else {
                            ultimoMensaje = "Bloqueada: repara los 3 sistemas y activa Protocolo en Z7.";
                        }
                        actualizarObjetivoYRuta();
                        return;
                    }
                    if (jugador.obtenerInventario().tiene(req)) {
                        jugador.usarObjeto(req);
                        mapa.abrirPuerta(idPuerta, req);
                        seguridad.report(Alerta(3, tiempoPartida, jugador.obtenerZona(),
                                                "Puerta forzada en Z" + std::to_string(jugador.obtenerZona())));
                        ultimoMensaje = "Puerta abierta con " + nombreAcceso(req) + "!";
                    } else {
                        ultimoMensaje = "Puerta cerrada: necesitas " + nombreAcceso(req) + ".";
                    }
                    actualizarObjetivoYRuta();
                    return;
                }
            }
        }

        //si no habia puerta cerrada cerca, revisa la terminal de esta habitacion
        int z = jugador.obtenerZona();
        if (z == 4) {
            if (sistemas.repararServidores()) {
                seguridad.report(Alerta(3, tiempoPartida, 4, "Servidores reparados en Z4"));
                ultimoMensaje = "Servidores reparados! (Z4)";
            } else {
                ultimoMensaje = "Los Servidores ya estan reparados.";
            }
        } else if (z == 5) {
            if (sistemas.repararVentilacion()) {
                seguridad.report(Alerta(3, tiempoPartida, 5, "Ventilacion reparada en Z5"));
                ultimoMensaje = "Ventilacion reparada! (Z5)";
            } else {
                ultimoMensaje = "La Ventilacion ya esta reparada.";
            }
        } else if (z == 8) {
            if (sistemas.repararGenerador()) {
                seguridad.report(Alerta(3, tiempoPartida, 8, "Generador reparado en Z8"));
                ultimoMensaje = "Generador reparado! (Z8)";
            } else {
                ultimoMensaje = "El Generador ya esta reparado.";
            }
        } else if (z == 7) {
            bool tieneCodigo = jugador.obtenerInventario().tiene(TipoAcceso::SALIDA);
            if (sistemas.activarProtocolo(tieneCodigo)) {
                mapa.abrirPuerta(10, TipoAcceso::SALIDA);
                seguridad.report(Alerta(2, tiempoPartida, 7, "Protocolo de evacuacion activado!"));
                ultimoMensaje = "Protocolo activado! Puerta del Hangar (Z9) desbloqueada!";
            } else if (sistemas.protocoloActivado()) {
                ultimoMensaje = "El Protocolo ya esta activo. Ve al Hangar (Z9)!";
            } else if (!sistemas.todosReparados()) {
                ultimoMensaje = "Aun faltan sistemas por reparar (Z4, Z5 y Z8).";
            } else {
                ultimoMensaje = "Necesitas el Codigo de Salida (en Lab 2, Z2).";
            }
        } else {
            ultimoMensaje = "No hay puerta cerrada ni terminal aqui.";
        }
        actualizarObjetivoYRuta();
    }
    
    //usar kit medico
    void accionCurar() {
        if (estadoActual != EstadoJuego::JUGANDO || ayudaAbierta) {
            return;
        }
        if (kitsMedicos <= 0) {
            ultimoMensaje = "No tienes Kits Medicos disponibles.";
            return;
        }
        if (jugador.obtenerVidas() >= VIDA_MAXIMA) {
            ultimoMensaje = "Ya tienes la vida al maximo.";
            return;
        }
        jugador.curar();
        kitsMedicos--;
        ultimoMensaje = "Kit Medico usado! Vidas: " + std::to_string(jugador.obtenerVidas()) +
                        "/" + std::to_string(VIDA_MAXIMA);
    }

    //lanzar pulso electromagnetico
    void accionEMP() {
        if (estadoActual != EstadoJuego::JUGANDO || ayudaAbierta) {
            return;
        }
        if (cargasEmp <= 0) {
            ultimoMensaje = "No te quedan cargas de Pulso EMP.";
            return;
        }
        cargasEmp--;
        tiempoOndaEmp = 0.45f;
        int aturdidos = seguridad.stunRobot(jugador.obtenerX(), jugador.obtenerY());
        ultimoMensaje = "Pulso EMP activado! Robots aturdidos: " + std::to_string(aturdidos) + ".";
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
    
    //geters y seters para la capa grafica
    const lab& obtenerMapa() const { return mapa; }
    const Jugador& obtenerJugador() const { return jugador; }
    const std::vector<Objeto>& obtenerObjetos() const { return objetosZona.obtenerObjetos(); }
    const PanelSistemas& obtenerSistemas() const { return sistemas; }
    const std::vector<Robot>& obtenerRobots() const { return robots; }
    const std::vector<int>& obtenerRutaDijkstra() const { return rutaSugerida; }
    const std::string& obtenerObjetivo() const { return objetivoActual; }
    std::string obtenerUltimaAlerta() const { return seguridad.ultimaAlertaTexto(); }
    int obtenerKitsMedicos() const { return kitsMedicos; }
    int obtenerCargasEmp() const { return cargasEmp; }
    float obtenerTiempoOndaEmp() const { return tiempoOndaEmp; }
    int obtenerZonasAlcanzables() const { return zonasAlcanzables; }
    
};