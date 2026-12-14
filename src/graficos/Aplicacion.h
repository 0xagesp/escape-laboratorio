#pragma once //evita redifiniciones sis e incluye mas de una vez 
#include <SFML/Graphics.hpp> 
#include <cmath> //para std::round redondear el temporizador
#include <cstddef> //para std::size_t
#include <optional> //ventana.pollEvent() devuelve un std::optional<>
#include <string>
#include <vector>
#include "../logica/Juego.h" //enlaza con toda la logica
#include "RenderMapa.h"
#include "RenderEntidades.h"
#include "Hud.h"

class Aplicacion {
private:
    sf::RenderWindow ventana;
    sf::Font fuente; //tipografia cargada se reutiliza para todos los textos
    sf::Clock relojDelta; //reloj de SFML que mide cuantos segundos exactos tarda cada fotograma
    Juego juego; // composicion, contiene un objeto juego y solo se comunica con el mediante
    //metodos publicos y getters const
    RenderMapa renderMapa;
    RenderEntidades renderEntidades;
    Hud hud;
    std::size_t      desplazamientoAyuda = 0; //indice de la primera liinea visibleal hacer scroll en ayuda

    static const std::size_t LINEAS_VISIBLES_AYUDA = 18; //cauntas lineas caben en el cuadro de ayuda

    sf::Texture texturaFondoMenu;
    bool tieneFondoMenu = false;

    // botones clickeables reutilizando Rect2d de Tipos.h
    Rect2d btnMenuIniciar  = {95.f, 275.f, 420.f, 64.f};
    Rect2d btnMenuAyuda    = {95.f, 360.f, 420.f, 60.f};
    Rect2d btnMenuSalir    = {95.f, 441.f, 420.f, 60.f};
    Rect2d btnFinReiniciar = {110.f, 595.f, 360.f, 52.f};
    Rect2d btnFinAyuda     = {495.f, 595.f, 320.f, 52.f};
    Rect2d btnFinMenu      = {840.f, 595.f, 330.f, 52.f};
    Rect2d btnAyudaCerrar  = {1005.f, 65.f, 115.f, 36.f};

    //auxiliares existen para no repetir codigo de sfml en cada pantalla
    // Auxiliar 1: dibuja un cuadro/panel con relleno y borde
    void dibujarPanel(float x, float y, float ancho, float alto,
        sf::Color relleno, sf::Color borde) {
         sf::RectangleShape sombra({ancho, alto});
        sombra.setPosition({x + 5.f, y + 6.f});
        sombra.setFillColor(sf::Color(0, 0, 0, 95));
        ventana.draw(sombra);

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

    void dibujarFondoMenu(){
        if(tieneFondoMenu){
            sf::Sprite spriteFondo(texturaFondoMenu);
            sf::Vector2u tam = texturaFondoMenu.getSize();
            if(tam.x > 0 && tam.y > 0){
                spriteFondo.setScale({1280.0f / static_cast<float>(tam.x), 
                720 / static_cast<float>(tam.y)});
            }
            ventana.draw(spriteFondo);

            sf::RectangleShape velo({1280.0f, 720.0f});
            velo.setPosition({0.0f, 0.0f});
            velo.setFillColor(sf::Color(8, 13, 24, 105));
            ventana.draw(velo);
        }
    }

    //boton con efecto hover
    void dibujarBoton(const Rect2d& rect, const std::string& etiqueta, sf::Color rellenoNormal,
    sf::Color rellenoHover, sf::Color borde, sf::Color colorTexto){
        sf::Vector2i mouse = sf::Mouse::getPosition(ventana);
        float mx = static_cast<float>(mouse.x);
        float my = static_cast<float>(mouse.y);

        sf::Color relleno = rellenoNormal;
        if(rect.contienePunto(mx, my)){
            relleno = rellenoHover;
        }
        dibujarPanel(rect.x, rect.y, rect.ancho, rect.alto, relleno, borde);
        sf::String textoUtf8 = sf::String::fromUtf8(etiqueta.begin(), etiqueta.end());
        sf::Text texto(fuente, textoUtf8, 17);
        texto.setStyle(sf::Text::Bold);
        texto.setFillColor(colorTexto);
        sf::FloatRect lim = texto.getLocalBounds();
        float tx = rect.x + (rect.ancho - lim.size.x)* 0.5f - lim.position.x;
        float ty = rect.y + (rect.alto - lim.size.y)* 0.5f - lim.position.y;
        texto.setPosition({std::round(tx), std::round(ty)});
        ventana.draw(texto);
    }

    std::string envolverTexto(const std::string& texto, std::size_t maxChars) {
        std::string resultado;
        std::size_t largoLinea = 0;
        std::size_t i = 0;

        while (i < texto.size()) {
            if (texto[i] == '\n') {
                resultado.push_back('\n');
                largoLinea = 0;
                i++;
                continue;
            }
            if (texto[i] == ' ') {
                i++;
                continue;
            }

            std::size_t inicio = i;
            while (i < texto.size() && texto[i] != ' ' && texto[i] != '\n') {
                i++;
            }
            std::string palabra = texto.substr(inicio, i - inicio);

            if (largoLinea > 0 && largoLinea + 1 + palabra.size() > maxChars) {
                resultado.push_back('\n');
                largoLinea = 0;
            } else if (largoLinea > 0) {
                resultado.push_back(' ');
                largoLinea++;
            }

            resultado += palabra;
            largoLinea += palabra.size();
        }
        return resultado;
    }


    void procesarEventos() { //vacia la cola de eventos del sistmea operativo cada cuadro
    while (const std::optional evento = ventana.pollEvent()) {
        if (evento->is<sf::Event::Closed>()) { //detecta el clic en X y cierra
            ventana.close();
        }else if(const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
            manejarTeclaAccion(tecla->code); //si fue cualquiera otra tecla, extrae su codigo y se lo manda a manejarTeclaAccion
            }
        else if(const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>()){
            if(clic->button == sf::Mouse::Button::Left){
                manejarClic(static_cast<float>(clic->position.x), static_cast<float>(clic->position.y));
                }
            }
            else if (const auto* rueda = evento->getIf<sf::Event::MouseWheelScrolled>()) {
        if (juego.ayudaVisible()) {
            std::size_t total = juego.lineasAyuda().size();
            std::size_t maxScroll = 0;
            if (total > LINEAS_VISIBLES_AYUDA) {
                maxScroll = total - LINEAS_VISIBLES_AYUDA;
            }
            if (rueda->delta > 0.0f && desplazamientoAyuda > 0) {
                desplazamientoAyuda--;
            } else if (rueda->delta < 0.0f && desplazamientoAyuda < maxScroll) {
                desplazamientoAyuda++;
            }
         }
     }
        }
    }


    void manejarClic(float mx, float my) {
        if (juego.ayudaVisible()) {
            if (btnAyudaCerrar.contienePunto(mx, my)) {
                juego.cerrarAyuda();
                relojDelta.restart();
            }
            return;
        }

        if (juego.estado() == EstadoJuego::MENU) {
            if (btnMenuIniciar.contienePunto(mx, my)) {
                relojDelta.restart();
                juego.nuevaPartida();
            } else if (btnMenuAyuda.contienePunto(mx, my)) {
                juego.alternarAyuda();
                desplazamientoAyuda = 0;
            } else if (btnMenuSalir.contienePunto(mx, my)) {
                ventana.close();
            }
            return;
        }

        if (juego.estado() == EstadoJuego::VICTORIA || juego.estado() == EstadoJuego::DERROTA) {
            if (btnFinReiniciar.contienePunto(mx, my)) {
                relojDelta.restart();
                juego.nuevaPartida();
            } else if (btnFinAyuda.contienePunto(mx, my)) {
                juego.alternarAyuda();
                desplazamientoAyuda = 0;
            } else if (btnFinMenu.contienePunto(mx, my)) {
                juego.irAlMenu();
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

        //tecla ESC fuera de ayuda, en menu cierra el juego, en otras pantallas vuelve al menu
        if (tecla == sf::Keyboard::Key::Escape) {
            if (juego.estado() == EstadoJuego::MENU) {
                ventana.close();
            } else {
                juego.irAlMenu();
            }
            return;
        }

        //en menu enter o espacio inician partida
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
            }else if (tecla == sf::Keyboard::Key::E) {
                juego.accionRecoger();
            }else if (tecla == sf::Keyboard::Key::F) {
                juego.accionInteractuar();
            }else if (tecla == sf::Keyboard::Key::M) {
                juego.accionCurar();
            }else if (tecla == sf::Keyboard::Key::Q) {
                juego.accionEMP();//se agregan faltantes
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
        renderEntidades.parpadeo(dt, juego.obtenerJugador());
        hud.actualizar(juego.obtenerJugador(), juego.tiempoRestante());
        hud.actualizarObjetivos(juego.obtenerSistemas());
        hud.establecerObjetivo(juego.obtenerObjetivo());
        hud.establecerAlerta(juego.obtenerUltimaAlerta());
        hud.actualizarRutaDijkstra(juego.obtenerRutaDijkstra());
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
        dibujarFondoMenu();

        // titulo grande centrado en negrita con sombra (sin caja que tape el fondo)
        std::string tituloStr = "ESCAPE DEL LABORATORIO"; 
        sf::String titUtf8 = sf::String::fromUtf8(tituloStr.begin(), tituloStr.end());
        sf::Text txtSombra(fuente, titUtf8, 46);
        txtSombra.setStyle(sf::Text::Bold);
        sf::FloatRect limT = txtSombra.getLocalBounds();
        float txTitulo = std::round((1280.f - limT.size.x) * 0.5f - limT.position.x);
        txtSombra.setPosition({txTitulo + 3.f, 65.f});
        txtSombra.setFillColor(sf::Color(0, 0, 0, 210));
        ventana.draw(txtSombra);

        sf::Text txtTitulo(fuente, titUtf8, 46);
        txtTitulo.setStyle(sf::Text::Bold);
        txtTitulo.setPosition({txTitulo, 62.f});
        txtTitulo.setFillColor(sf::Color(110, 235, 255));
        ventana.draw(txtTitulo);

        // linea neon bajo el titulo y subtitulo corto
        sf::RectangleShape linea({620.f, 3.f});
        linea.setPosition({330.f, 128.f});
        linea.setFillColor(sf::Color(0, 215, 255, 220));
        ventana.draw(linea);

        dibujarTexto("Escapa en menos de 180s   |   Repara los 3 sistemas   |   Evade los robots",
                     16, 355.f, 144.f, sf::Color(220, 235, 250));

        // columna izquierda: botones principales estilo videojuego
        dibujarBoton(btnMenuIniciar, "INICIAR PARTIDA  [ENTER]",
                     sf::Color(18, 98, 72, 235), sf::Color(28, 138, 102, 250),
                     sf::Color(70, 245, 175), sf::Color(240, 255, 248));
        dibujarBoton(btnMenuAyuda, "GUIA Y CONTROLES  [H]",
                     sf::Color(22, 62, 104, 235), sf::Color(34, 92, 152, 250),
                     sf::Color(80, 215, 255), sf::Color(235, 248, 255));
        dibujarBoton(btnMenuSalir, "SALIR  [ESC]",
                     sf::Color(96, 28, 38, 235), sf::Color(140, 42, 56, 250),
                     sf::Color(245, 95, 108), sf::Color(255, 238, 240));

        dibujarTexto("WASD Mover  |  E Recoger  |  F Interactuar  |  Q EMP  |  M Curar",
                     13, 95.f, 522.f, sf::Color(195, 218, 240));

        // columna derecha: panel compacto del ranking AVL (datos/records.dat)
        dibujarPanel(695.f, 225.f, 490.f, 395.f, sf::Color(12, 20, 34, 205), sf::Color(0, 195, 245));
        dibujarTexto("TOP RECORDS  (ARBOL AVL)", 18, 720.f, 244.f, sf::Color(100, 235, 255));

        std::vector<Record> records = juego.ranking().enOrden();
        if (records.empty()) {
            dibujarTexto("Sin records guardados aun.\nEscapa para registrar tu primer tiempo.",
                         15, 720.f, 295.f, sf::Color(185, 205, 225));
        } else {
            std::size_t limite = records.size();
            if (limite > 6) {
                limite = 6;
            }
            for (std::size_t i = 0; i < limite; i++) {
                float yFila = 286.f + static_cast<float>(i) * 52.f;
                sf::Color bordeFila = sf::Color(55, 95, 145);
                sf::Color colorTexto = sf::Color(225, 235, 245);
                if (i == 0) {
                    bordeFila = sf::Color(255, 210, 75);
                    colorTexto = sf::Color(255, 232, 125);
                } else if (i == 1) {
                    bordeFila = sf::Color(190, 205, 220);
                } else if (i == 2) {
                    bordeFila = sf::Color(215, 145, 90);
                }
                dibujarPanel(720.f, yFila, 440.f, 44.f, sf::Color(20, 32, 52, 230), bordeFila);

                std::string fila = "#" + std::to_string(i + 1) +
                                   "   " + std::to_string(records[i].tiempoSegundos) + " seg" +
                                   "  |  Partida #" + std::to_string(records[i].idPartida) +
                                   "  |  Vida " + std::to_string(records[i].vidaRestante) +
                                   "/" + std::to_string(VIDA_MAXIMA);
                dibujarTexto(fila, 15, 738.f, yFila + 11.f, colorTexto);
            }
        }

        dibujarTexto("Estructuras de Datos II y Programacion II  |  C++17 + SFML 3",
                     13, 95.f, 678.f, sf::Color(175, 200, 225));
    }

    //pantalla de partida en curso, falta Mapa, Entidades y HUD
    //divide la pantalla en dos
    void dibujarPartida() {
    //paneles base mapa arriba-izquierda, registro abajo-izquierda, HUD a la derecha
    dibujarPanel(10.f, 10.f, 895.f, 540.f, sf::Color(14, 20, 32), sf::Color(55, 95, 145));
    dibujarPanel(10.f, 560.f, 895.f, 150.f, sf::Color(16, 24, 38), sf::Color(60, 115, 170));
    dibujarPanel(915.f, 10.f, 355.f, 700.f, sf::Color(20, 28, 42), sf::Color(70, 120, 175));

    //camara (sf::View) ajustada para mostrar las 10 zonas
    sf::View vistaMapa({592.f, 275.f}, {1184.f, 710.f});
    vistaMapa.setViewport(sf::FloatRect({14.f / 1280.f, 14.f / 720.f}, {887.f / 1280.f, 532.f / 720.f}));
    ventana.setView(vistaMapa);

    //mapa y puertas
    renderMapa.dibujar(ventana, juego.obtenerMapa());

    //etiquetas de cuartos, camaras, ruta Dijkstra y terminales
    const std::vector<Habitacion>& habs = juego.obtenerMapa().obtenerHabitaciones();
    for (std::size_t i = 0; i < habs.size(); i++) {
        std::string etiq = "Z" + std::to_string(habs[i].id) + " " + habs[i].nombre;
        sf::RectangleShape placa({static_cast<float>(etiq.size()) * 6.5f + 8.f, 15.f});
        placa.setPosition({habs[i].rectangulo.x + 1.f, habs[i].rectangulo.y - 16.f});
        placa.setFillColor(sf::Color(8, 14, 24, 210));
        ventana.draw(placa);
        dibujarTexto(etiq, 11, habs[i].rectangulo.x + 4.f, habs[i].rectangulo.y - 16.f,
                       sf::Color(200, 228, 255));
        if (habs[i].tieneCamara) {
              sf::CircleShape cam(4.f);
            cam.setOrigin({4.f, 4.f});
              cam.setPosition({habs[i].rectangulo.x + habs[i].rectangulo.ancho - 10.f,
                               habs[i].rectangulo.y + 10.f});
            cam.setFillColor(sf::Color(255, 55, 55));
            ventana.draw(cam);
            dibujarTexto("CAM", 10, habs[i].rectangulo.x + habs[i].rectangulo.ancho - 38.f,
                        habs[i].rectangulo.y + 3.f, sf::Color(255, 125, 125));
        }
    }

      const std::vector<int>& ruta = juego.obtenerRutaDijkstra();
    if (ruta.size() >= 2) {
        for (std::size_t i = 0; i + 1 < ruta.size(); i++) {
            int zA = ruta[i];
            int zB = ruta[i + 1];
            if (zA >= 0 && zA < static_cast<int>(habs.size()) &&
                zB >= 0 && zB < static_cast<int>(habs.size())) {
                sf::Vertex linea[2];
                linea[0].position = {habs[static_cast<std::size_t>(zA)].rectangulo.centroX(),
                                       habs[static_cast<std::size_t>(zA)].rectangulo.centroY()};
                linea[0].color = sf::Color(0, 235, 255, 150);
                linea[1].position = {habs[static_cast<std::size_t>(zB)].rectangulo.centroX(),
                                       habs[static_cast<std::size_t>(zB)].rectangulo.centroY()};
                linea[1].color = sf::Color(0, 235, 255, 150);
                ventana.draw(linea, 2, sf::PrimitiveType::Lines);
            }
        }
    }

    int zonasTerm[4] = {4, 5, 8, 7};
    bool termListas[4] = {
        juego.obtenerSistemas().servidoresReparados(),
        juego.obtenerSistemas().ventilacionReparada(),
        juego.obtenerSistemas().generadorRepearado(),
        juego.obtenerSistemas().protocoloActivado()
    };
    const char* nomTerm[4] = {"SERV", "VENT", "GEN", "PROT"};
    for (int t = 0; t < 4; t++) {
        std::size_t idx = static_cast<std::size_t>(zonasTerm[t]);
        if (idx < habs.size()) {
            float tx = habs[idx].rectangulo.centroX();
            float ty = habs[idx].rectangulo.y + 18.f;
            sf::RectangleShape caja({42.f, 16.f});
            caja.setOrigin({21.f, 8.f});
            caja.setPosition({tx, ty});
            if (termListas[t]) {
                caja.setFillColor(sf::Color(22, 130, 72, 225));
                caja.setOutlineColor(sf::Color(110, 255, 175));
            }else {
                caja.setFillColor(sf::Color(140, 38, 45, 225));
                caja.setOutlineColor(sf::Color(255, 200, 75));
            }
            caja.setOutlineThickness(1.5f);
            ventana.draw(caja);
            dibujarTexto(nomTerm[t], 10, tx - 15.f, ty - 7.f, sf::Color::White);
          }
      }

      //onda expansiva visual del pulso
    if (juego.obtenerTiempoOndaEmp() > 0.0f) {
        float progreso = 1.0f - (juego.obtenerTiempoOndaEmp() / 0.45f);
        float radOnda = 20.f + progreso * 145.f;
        sf::CircleShape onda(radOnda);
        onda.setOrigin({radOnda, radOnda});
        onda.setPosition({juego.obtenerJugador().obtenerX(), juego.obtenerJugador().obtenerY()});
        onda.setFillColor(sf::Color(0, 220, 255, 35));
        onda.setOutlineColor(sf::Color(90, 245, 255, 210));
        onda.setOutlineThickness(2.5f);
        ventana.draw(onda);
      }

    //objetos, jugador y robots chags + sprite de Dulce)
    renderEntidades.dibujar(ventana, juego.obtenerJugador(),
                              juego.obtenerObjetos(), juego.obtenerRobots());
    //para etiquetas de objetos
    const std::vector<Objeto>& objs = juego.obtenerObjetos();
        for (std::size_t i = 0; i < objs.size(); i++) {
            if (objs[i].yarecogido()) {
                continue;
            }
            std::string tag = "ITEM";
            TipoAcceso t = objs[i].obtenerTipo();
            if (t == TipoAcceso::TARJETA_AZUL) tag = "AZUL";
            else if (t == TipoAcceso::TARJETA_ROJA) tag = "ROJA";
            else if (t == TipoAcceso::HERRAMIENTA) tag = "HERR";
            else if (t == TipoAcceso::ENERGIA) tag = "ENER";
            else if (t == TipoAcceso::SALIDA) tag = "COD";
            else if (objs[i].obnombre().find("EMP") != std::string::npos) tag = "EMP";
            else tag = "KIT";
            dibujarTexto(tag, 9, objs[i].obtenerX() - 12.f, objs[i].obtenerY() + 9.f, sf::Color::White);
        }
    //vista normal 1280x720 para barra inferior y HUD 
    ventana.setView(ventana.getDefaultView());

    dibujarTexto("REGISTRO DE MISION", 15, 28.f, 570.f, sf::Color(100, 230, 255));
    dibujarTexto(envolverTexto(juego.mensaje(), 86), 15, 28.f, 598.f, sf::Color(235, 242, 252));
    std::string infoExtra = "[M] Kits Medicos: " + std::to_string(juego.obtenerKitsMedicos()) +
                              "    |    [Q] Pulsos EMP: " + std::to_string(juego.obtenerCargasEmp()) +
                              "    |    Zonas abiertas (DFS): " + std::to_string(juego.obtenerZonasAlcanzables()) + "/10";
    dibujarTexto(infoExtra, 14, 28.f, 650.f, sf::Color(255, 220, 105));
    dibujarTexto("[WASD] Mover  |  [E] Recoger  |  [F] Puerta / Terminal  |  [M] Curar  |  [Q] EMP  |  [H] Ayuda  |  [R] Reiniciar  |  [ESC] Menu",
                   12, 28.f, 682.f, sf::Color(175, 205, 232));

    //HUD completo en el panel derecho
    dibujarTexto("HUD DE PARTIDA", 20, 940.f, 30.f, sf::Color(100, 225, 255));
    hud.dibujar(ventana, fuente);
    }

    void dibujarFin() {//dependiendo el estado cambia el diseño verde vicotria, rojo derrota
        bool esVictoria = (juego.estado() == EstadoJuego::VICTORIA);
        sf::Color colorBorde = sf::Color(235, 75, 75);
        std::string titulo = "MISION FALLIDA - DERROTA";
        if (esVictoria) {
            colorBorde = sf::Color(60, 230, 140);
            titulo = "EVACUACION COMPLETADA - VICTORIA";
        }

        dibujarPanel(60.f, 45.f, 1160.f, 630.f, sf::Color(16, 22, 34, 230), colorBorde);
        dibujarTexto(titulo, 26, 110.f, 80.f, colorBorde);
        dibujarTexto(juego.mensaje(), 16, 110.f, 130.f, sf::Color(230, 235, 245));

        dibujarTexto("RANKING DE MEJORES TIEMPOS (INORDEN AVL):", 18, 110.f, 200.f, sf::Color(100, 230, 255));
        std::vector<Record> records = juego.ranking().enOrden();
        std::size_t limite = records.size();
        if (limite > 6) {
            limite = 6;
        }
        for (std::size_t i = 0; i < limite; i++) {
        float yFila = 238.f + static_cast<float>(i) * 56.f;
        sf::Color bordeFila = sf::Color(55, 95, 145);
        sf::Color colorTexto = sf::Color(225, 235, 245);
        if (i == 0) {
            bordeFila = sf::Color(255, 210, 75);
            colorTexto = sf::Color(255, 230, 120);
        }else if (i == 1) {
            bordeFila = sf::Color(190, 205, 220);
        }else if (i == 2) {
            bordeFila = sf::Color(215, 145, 90);
        }
        dibujarPanel(110.f, yFila, 1060.f, 46.f, sf::Color(22, 34, 54, 235), bordeFila);

        std::string fila = "#" + std::to_string(i + 1) +
                        "   " + std::to_string(records[i].tiempoSegundos) + " seg" +
                        "  |  Partida #" + std::to_string(records[i].idPartida) +
                        "  |  Vida " + std::to_string(records[i].vidaRestante) +
                        "/" + std::to_string(VIDA_MAXIMA);
        dibujarTexto(fila, 15, 130.f, yFila + 12.f, colorTexto);
        }

        dibujarBoton(btnFinReiniciar, "NUEVA PARTIDA [R]", sf::Color(20, 88, 68, 235), sf::Color(30, 125, 95, 245),
        sf::Color(70, 240, 175), sf::Color(235, 255, 245));
        dibujarBoton(btnFinAyuda, "VER AYUDA [H]", sf::Color(24, 58, 96, 235), sf::Color(36, 86, 140, 245),
        sf::Color(80, 210, 255), sf::Color(230, 245, 255));
        dibujarBoton(btnFinMenu, "VOLVER AL MENU [ESC]", sf::Color(48, 58, 82, 235), sf::Color(70, 85, 118, 245),
        sf::Color(160, 185, 220), sf::Color(235, 242, 255));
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
        dibujarBoton(btnAyudaCerrar, "CERRAR [X]", sf::Color(92, 30, 40, 235), sf::Color(135, 42, 55, 245),
        sf::Color(240, 100, 110), sf::Color(255, 235, 238));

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
                dibujarTexto(lineas[i], 16, 175.f, y, sf::Color(220, 232, 245));
                y += 26.f;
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
        if (!fuente.openFromFile("C:/Windows/Fonts/segoeui.ttf")) {
            if (!fuente.openFromFile("C:/Windows/Fonts/consola.ttf")) {
                (void)fuente.openFromFile("C:/Windows/Fonts/arial.ttf");
            }
        }
        tieneFondoMenu = texturaFondoMenu.loadFromFile("assets/imagenes/fondo_menu.jpg");
        renderEntidades.loadFont("C:/Windows/Fonts/segoeui.ttf");
        renderEntidades.loadTxPersonajes("assets/personajes/cientifica_frente.png", "", "", "");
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