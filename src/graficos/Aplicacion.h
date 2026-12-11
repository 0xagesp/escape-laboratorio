#pragma once //evita redifiniciones sis e incluye mas de una vez 
#include <SFML/Graphics.hpp> 
#include <cmath> //para std::round redondear el temporizador
#include <cstddef> //para std::size_t
#include <optional> //ventana.pollEvent() devuelve un std::optional<>
#include <string>
#include <vector>
#include "../logica/Juego.h" //enlaza con toda la logica

class Aplicacion {
private:
    sf::RenderWindow ventana;
    sf::Font fuente; //tipografia cargada se reutiliza para todos los textos
    sf::Clock relojDelta; //reloj de SFML que mide cuantos segundos exactos tarda cada fotograma
    Juego juego; // composicion, contiene un objeto juego y solo se comunica con el mediante
    //metodos publicos y getters const
    std::size_t      desplazamientoAyuda = 0; //indice de la primera liinea visibleal hacer scroll en ayuda

    static const std::size_t LINEAS_VISIBLES_AYUDA = 24; //cauntas lineas caben en el cuadro de ayuda

    //auxiliares existen para no repetir codigo de sfml en cada pantalla
    // Auxiliar 1: dibuja un cuadro/panel con relleno y borde
    void dibujarPanel(float x, float y, float ancho, float alto,
                      sf::Color relleno, sf::Color borde) {
        sf::RectangleShape caja({ancho, alto});
        caja.setPosition({x, y});
        caja.setFillColor(relleno);
        caja.setOutlineThickness(2.0f);
        caja.setOutlineColor(borde);
        ventana.draw(caja);
    } //crea un df::rectangleshape con tamaño, posicion y color de relleno

    // Auxiliar 2: dibuja texto en pantalla (fromUtf8 permite mostrar acentos y ñ)
    void dibujarTexto(const std::string& cadena, unsigned int tamano,
                      float x, float y, sf::Color color) {
        sf::String textoUtf8 = sf::String::fromUtf8(cadena.begin(), cadena.end());
        sf::Text texto(fuente, textoUtf8, tamano);
        texto.setPosition({std::round(x), std::round(y)});
        texto.setFillColor(color);
        ventana.draw(texto);
    } //sf::string convierte std::string a UTF-8 para que acentos y ñ salgan bien
    //sf::text en sfml 3 el constructor pide la fuente desde el inicio
    //std::round evita coordenadas decimales


    void procesarEventos() { //vacia la cola de eventos del sistmea operativo cada cuadro
    while (const std::optional evento = ventana.pollEvent()) {
        if (evento->is<sf::Event::Closed>()) { //detecta el clic en X y cierra
            ventana.close();
        } else if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
            manejarTeclaAccion(tecla->code); //si fue cualquiera otra tecla, extrae su codigo y se lo manda a manejarTeclaAccion
            }
        }
    }

    void manejarTeclaAccion(sf::Keyboard::Key tecla) {
        // tecla H: abre o cierra el panel de ayuda (y pausa la partida si estas jugando)
        if (tecla == sf::Keyboard::Key::H) {
            juego.alternarAyuda();
            if (juego.ayudaVisible()) {
                desplazamientoAyuda = 0; //al abrir reincia el scroll a 0
            } else {
                relojDelta.restart(); // evita que el tiempo pasado en ayuda se sume 
            }
            return;
        }

        // Si la ayuda esta abierta, solo atendemos scroll y ESC para cerrarla
        //calcula el maximo de de scroll
        if (juego.ayudaVisible()) { 
            std::size_t total = juego.lineasAyuda().size();
            std::size_t maxScroll = 0;
            if (total > LINEAS_VISIBLES_AYUDA) {
                maxScroll = total - LINEAS_VISIBLES_AYUDA; //para que no de numero negativo por ser size_t
            } //

            if (tecla == sf::Keyboard::Key::Escape) {
                juego.cerrarAyuda();
                relojDelta.restart();
            } else if (tecla == sf::Keyboard::Key::Up || tecla == sf::Keyboard::Key::W) {
                if (desplazamientoAyuda > 0) {
                    desplazamientoAyuda--;
                }
            } else if (tecla == sf::Keyboard::Key::Down || tecla == sf::Keyboard::Key::S) {
                if (desplazamientoAyuda < maxScroll) {
                    desplazamientoAyuda++;
                }
            }//permite cerrar con ESX, y moverse con W,S o arriba y abajo
            return; //return para bloquear las demas teclas
        }

        //tecla ESC fuera de ayuda, en MENU cierra el juego, en otras pantallas vuelve al MENU
        if (tecla == sf::Keyboard::Key::Escape) {
            if (juego.estado() == EstadoJuego::MENU) {
                ventana.close();
            } else {
                juego.irAlMenu();
            }
            return;
        }

        //en MENU Enter o Espacio inician partida
        if (juego.estado() == EstadoJuego::MENU) {
            if (tecla == sf::Keyboard::Key::Enter || tecla == sf::Keyboard::Key::Space) {
                relojDelta.restart();
                juego.nuevaPartida();
            }
            return;
        }

        //en VICTORIA o DERROTA R o Enter reinician partida
        if (juego.estado() == EstadoJuego::VICTORIA || juego.estado() == EstadoJuego::DERROTA) {
            if (tecla == sf::Keyboard::Key::R || tecla == sf::Keyboard::Key::Enter) {
                relojDelta.restart();
                juego.nuevaPartida();
            }
            return;
        }

        //en JUGANDO R reinicia la partida,aqui faltarian E, F, M y Q)
        if (juego.estado() == EstadoJuego::JUGANDO) {
            if (tecla == sf::Keyboard::Key::R) {
                relojDelta.restart();
                juego.nuevaPartida();
            }
        }
    }

    //lectura continua de WASD / Flechas en cada fotograma
    void actualizarTiempoReal(float dt) {
        if (juego.estado() != EstadoJuego::JUGANDO || juego.ayudaVisible()) {
            return;
        }

        float dirX = 0.0f;
        float dirY = 0.0f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            dirY -= 1.0f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            dirY += 1.0f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            dirX -= 1.0f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            dirX += 1.0f;
        }

        juego.actualizar(dt, dirX, dirY);
    }//se usa sf::keyboard::iskeypressed en lugar de pollevent porque solo se lee una vez al oprimir
    //mientras que keypressed actualiza en cada fotograma

        void dibujar() {
        ventana.clear(sf::Color(11, 15, 23)); //ventana clear limpia el fotograma anterior y dibuja una pantalla plana

        if (juego.estado() == EstadoJuego::MENU) {
            dibujarMenu();
        } else if (juego.estado() == EstadoJuego::JUGANDO) {
            dibujarPartida();
        } else {
            dibujarFin();
        }//segun el estado pinta el menu, el mapa, o pantalla final

        // Si la ayuda esta abierta, se dibuja encima de cualquier pantalla
        if (juego.ayudaVisible()) {
            dibujarAyuda();
        }

        ventana.display(); //muestra el fotograma en pantalla
    }

    void dibujarMenu() {
        //dibuja encabezado, objetivo, controles y un top de records
        dibujarPanel(40.f, 28.f, 1200.f, 664.f, sf::Color(16, 23, 36), sf::Color(45, 110, 170));
        dibujarPanel(75.f, 48.f, 1130.f, 95.f, sf::Color(22, 34, 54), sf::Color(0, 200, 255));
        dibujarTexto("ESCAPE DEL LABORATORIO ", 26, 105.f, 62.f, sf::Color(80, 225, 255));
        dibujarTexto("Estructuras de Datos II y Programacion II | C++17 + SFML 3", 15, 105.f, 102.f, sf::Color(180, 210, 235));

        //panel izquierdo, objetivo y controles
        dibujarPanel(75.f, 165.f, 600.f, 420.f, sf::Color(20, 29, 44), sf::Color(60, 95, 140));
        dibujarTexto("OBJETIVO Y CONTROLES", 18, 100.f, 185.f, sf::Color(255, 210, 80));
        dibujarTexto(
            "Escapa del laboratorio antes de 180 segundos.\n"
            "Repara los sistemas principales, evade a los robots\n"
            "centinela y desbloquea la salida hacia el Hangar.\n\n"
            "[W/A/S/D] o [Flechas] : Moverse\n"
            "[E] : Recoger objetos\n"
            "[F] : Interactuar / Puertas / Terminales\n"
            "[M] : Kit Medico   |   [Q] : Pulso EMP\n"
            "[H] : Abrir/cerrar Ayuda (pausa en partida)\n"
            "[R] : Reiniciar    |   [ESC] : Menu / Salir",
            15, 100.f, 225.f, sf::Color(215, 225, 238));

        //panel derecho, top de records reales del Arbol AVL (datos/records.dat)
        dibujarPanel(705.f, 165.f, 500.f, 420.f, sf::Color(20, 29, 44), sf::Color(0, 190, 240));
        dibujarTexto("TOP RECORDS (ARBOL AVL)", 17, 730.f, 185.f, sf::Color(100, 230, 255));

        std::vector<Record> records = juego.ranking().enOrden();//llamada recorrido inorden
        if (records.empty()) {//por si aun no hay records
            dibujarTexto("Sin records guardados aun.\nEscapa para registrar tu primer tiempo.",
                         15, 730.f, 240.f, sf::Color(180, 195, 215));
        } else {
            std::size_t limite = records.size();
            if (limite > 6) {
                limite = 6;
            }
            for (std::size_t i = 0; i < limite; i++) {
                std::string fila = "#" + std::to_string(i + 1) +
                                   "   " + std::to_string(records[i].tiempoSegundos) + " seg" +
                                   "  |  Partida #" + std::to_string(records[i].idPartida) +
                                   "  |  Vida " + std::to_string(records[i].vidaRestante) +
                                   "/" + std::to_string(VIDA_MAXIMA);
                sf::Color colorFila = sf::Color(220, 232, 245);
                if (i == 0) {
                    colorFila = sf::Color(125, 255, 180); //primer lugar en verde
                }
                dibujarTexto(fila, 15, 730.f, 240.f + static_cast<float>(i) * 38.f, colorFila);
            }
        }

        //barra para inicio
        dibujarPanel(75.f, 608.f, 1130.f, 54.f, sf::Color(18, 58, 48), sf::Color(60, 235, 160));
        dibujarTexto("[ENTER] o [ESPACIO] Iniciar partida   |   [H] Ver ayuda   |   [ESC] Salir",
                     17, 230.f, 623.f, sf::Color(130, 255, 190));
    }

    //pantalla de partida en curso, falta Mapa, Entidades y HUD
    //divide la pantalla en dos
    void dibujarPartida() {
        //area izquierda (0..910) para el mapa de oscar y entidades de chags
        dibujarPanel(10.f, 10.f, 895.f, 700.f, sf::Color(18, 24, 36), sf::Color(55, 85, 125));
        dibujarTexto("ZONA DE MAPA Y ENTIDADES ",
                     18, 120.f, 330.f, sf::Color(150, 185, 220));

        //area derecha (915..1280) para el HUD de dulce
        dibujarPanel(915.f, 10.f, 355.f, 700.f, sf::Color(20, 28, 42), sf::Color(70, 120, 175));
        dibujarTexto("HUD DE PARTIDA", 18, 940.f, 30.f, sf::Color(100, 225, 255));

        int segRestantes = static_cast<int>(std::ceil(juego.tiempoRestante()));
        dibujarTexto("Tiempo restante: " + std::to_string(segRestantes) + " s",
                     18, 940.f, 80.f, sf::Color(255, 220, 100)); //tiempo restante
        dibujarTexto(juego.mensaje(), 13, 940.f, 140.f, sf::Color(215, 225, 240));
        dibujarTexto("[H] Ayuda (Pausa)\n[R] Reiniciar\n[ESC] Volver al Menu",
                     14, 940.f, 610.f, sf::Color(175, 200, 225));
    }

    void dibujarFin() {//dependiendo el estado cambia el diseño verde vicotria, rojo derrota
        bool esVictoria = (juego.estado() == EstadoJuego::VICTORIA);
        sf::Color colorBorde = sf::Color(235, 75, 75);
        std::string titulo = "MISION FALLIDA - DERROTA";
        if (esVictoria) {
            colorBorde = sf::Color(60, 230, 140);
            titulo = "EVACUACION COMPLETADA - VICTORIA";
        }

        dibujarPanel(60.f, 45.f, 1160.f, 630.f, sf::Color(16, 22, 34), colorBorde);
        dibujarTexto(titulo, 26, 110.f, 80.f, colorBorde);
        dibujarTexto(juego.mensaje(), 16, 110.f, 130.f, sf::Color(230, 235, 245));

        dibujarTexto("RANKING DE MEJORES TIEMPOS (INORDEN AVL):", 18, 110.f, 200.f, sf::Color(100, 230, 255));
        std::vector<Record> records = juego.ranking().enOrden();
        std::size_t limite = records.size();
        if (limite > 8) {
            limite = 8;
        }
        for (std::size_t i = 0; i < limite; i++) {
            std::string fila = "#" + std::to_string(i + 1) +
                               "   " + std::to_string(records[i].tiempoSegundos) + " seg" +
                               "  |  Partida #" + std::to_string(records[i].idPartida) +
                               "  |  Vida " + std::to_string(records[i].vidaRestante) +
                               "/" + std::to_string(VIDA_MAXIMA);
            dibujarTexto(fila, 15, 110.f, 245.f + static_cast<float>(i) * 34.f, sf::Color(225, 235, 245));
        }

        dibujarTexto("[R] o [ENTER] Nueva partida   |   [H] Ayuda   |   [ESC] Menu",
                     16, 110.f, 610.f, sf::Color(240, 245, 255));
    }

    void dibujarAyuda() {
        //velo oscuro semitransparente detras del panel de ayuda
        sf::RectangleShape velo({1280.f, 720.f});
        velo.setPosition({0.f, 0.f});
        velo.setFillColor(sf::Color(6, 10, 18, 210));
        ventana.draw(velo);

        dibujarPanel(140.f, 50.f, 1000.f, 620.f, sf::Color(18, 26, 40), sf::Color(75, 210, 255));

        std::string titulo = "GUIA DE AYUDA (assets/ayuda.txt)";
        if (juego.estado() == EstadoJuego::JUGANDO) {
            titulo += "  [PARTIDA EN PAUSA]";
        }
        dibujarTexto(titulo, 18, 175.f, 75.f, sf::Color(125, 235, 255));

        const std::vector<std::string>& lineas = juego.lineasAyuda();
        if (lineas.empty()) {
            dibujarTexto("No se encontro assets/ayuda.txt.", 15, 175.f, 130.f, sf::Color(240, 180, 120));
        } else {
            std::size_t inicio = desplazamientoAyuda;
            if (inicio > lineas.size()) {
                inicio = lineas.size();
            }
            std::size_t fin = inicio + LINEAS_VISIBLES_AYUDA;
            if (fin > lineas.size()) {
                fin = lineas.size();
            }

            float y = 125.f;
            for (std::size_t i = inicio; i < fin; i++) {
                dibujarTexto(lineas[i], 14, 175.f, y, sf::Color(220, 232, 245));
                y += 20.f;
            }
        }

        dibujarTexto("[Arriba / Abajo] o [W / S] Desplazar   |   [H] o [ESC] Cerrar ayuda",
                     14, 175.f, 625.f, sf::Color(165, 225, 255));
    }
public:
    //constructor para abrir la ventana 1280*720 limitado a 60fps
    Aplicacion() {
        ventana.create(sf::VideoMode({1280u, 720u}), "Escape del Laboratorio");
        ventana.setFramerateLimit(60);

        //carga fuente del proyecto si no existe, usa fuentes de windows como respaldo
        if (!fuente.openFromFile("assets/fuentes/DejaVuSans.ttf")) {
            if (!fuente.openFromFile("C:/Windows/Fonts/consola.ttf")) {
                (void)fuente.openFromFile("C:/Windows/Fonts/arial.ttf");
            }
        }
    }

    void ejecutar() {//loop principal
        relojDelta.restart();

        while (ventana.isOpen()) {
            //acotamos dt a 0.1 s para evitar saltos grandes si mueves la ventana
            float dt = relojDelta.restart().asSeconds();
            if (dt > 0.1f) {
                dt = 0.1f;
            }//se topa a 0.1 para evitar que haya bugs al mover el ejecutable

            //orden estricto del videojuego
            procesarEventos();//entrada
            actualizarTiempoReal(dt);//logica
            dibujar();//graficos
        }
    }
};