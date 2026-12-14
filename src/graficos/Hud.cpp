#include "Hud.h"
using namespace std;

Hud::Hud(){
    vidas=VIDA_MAXIMA;
    tiempo=TIEMPO_LIMITE;
    zonaActual=SIN_ZONA;
    objetivo="Reparar los sistemas";
    tarjetaAzul=0;
    tarjetaRoja=0;
    herramientas=0;
    energia=0;
    generadorListo=false;
    servidoresListos=false;
    ventilacionLista=false;
    protocoloListo=false;
    alerta="Sin alertas";
    estadoJugador="Normal";
}
void Hud::actualizar(const Jugador& jugador,float tiempoRestante){
    actualizarJugador(jugador);
    tiempo=tiempoRestante;
}
void Hud::establecerObjetivo(std::string nuevoObjetivo){
    objetivo=nuevoObjetivo;
}
int Hud::obtenerVidas()const{
    return vidas;
}
float Hud::obtenerTiempo()const{
    return tiempo;
}
int Hud::obtenerZona()const{
    return zonaActual;
}
std::string Hud::obtenerObjetivo()const{
    return objetivo;
}
void Hud::dibujar(sf::RenderWindow& ventana,sf::Font& fuente){
    sf::Text texto(fuente,"",18);
    texto.setFillColor(sf::Color::White);
    texto.setString("VIDAS: "+to_string(vidas));
    texto.setPosition({940.f,90.f});
    ventana.draw(texto);
    if(tiempo>60)
        texto.setFillColor(sf::Color::Green);
    else if(tiempo>30)
        texto.setFillColor(sf::Color::Yellow);
    else
        texto.setFillColor(sf::Color::Red);
    texto.setString("TIEMPO: "+to_string(static_cast<int>(tiempo)));
    texto.setPosition({940.f,130.f});
    ventana.draw(texto);
    texto.setFillColor(sf::Color::White);
    texto.setString("ZONA: "+to_string(zonaActual));
    texto.setPosition({940.f,170.f});
    ventana.draw(texto);
    texto.setString("OBJETIVO: "+objetivo);
    texto.setPosition({940.f,210.f});
    ventana.draw(texto);
    texto.setString("INVENTARIO");
    texto.setPosition({940.f,270.f});
    ventana.draw(texto);
    texto.setString("Tarjeta azul: "+to_string(tarjetaAzul));
    texto.setPosition({940.f,310.f});
    ventana.draw(texto);
    texto.setString("Tarjeta roja: "+to_string(tarjetaRoja));
    texto.setPosition({940.f,340.f});
    ventana.draw(texto);
    texto.setString("Herramientas: "+to_string(herramientas));
    texto.setPosition({940.f,370.f});
    ventana.draw(texto);
    texto.setString("Energia: "+to_string(energia));
    texto.setPosition({940.f,400.f});
    ventana.draw(texto);
    texto.setString("SISTEMAS");
    texto.setPosition({940.f,450.f});
    ventana.draw(texto);
    texto.setString(string(generadorListo?"[X] ":"[ ] ")+"Generador");
    texto.setPosition({940.f,480.f});
    ventana.draw(texto);
    texto.setString(string(servidoresListos?"[X] ":"[ ] ")+"Servidores");
    texto.setPosition({940.f,510.f});
    ventana.draw(texto);
    texto.setString(string(ventilacionLista?"[X] ":"[ ] ")+"Ventilacion");
    texto.setPosition({940.f,540.f});
    ventana.draw(texto);
    texto.setString(string(protocoloListo?"[X] ":"[ ] ")+"Protocolo");
    texto.setPosition({940.f,570.f});
    ventana.draw(texto);
    texto.setFillColor(sf::Color::White);
    texto.setString("Estado: "+estadoJugador);
    texto.setPosition({940.f,595.f});
    ventana.draw(texto);
    texto.setFillColor(sf::Color::Red);
    texto.setString("ALERTA: "+alerta);
    texto.setPosition({940.f,620.f});
    ventana.draw(texto);
    texto.setFillColor(sf::Color::White);
    texto.setString("CONTROLES");
    texto.setPosition({940.f,650.f});
    ventana.draw(texto);
    texto.setString("WASD: Moverse");
    texto.setPosition({940.f,675.f});
    ventana.draw(texto);
    string textoRuta="RUTA: ";
    if(rutaDijkstra.empty()){
        textoRuta+="Sin calcular";
    }
    else{
        for(int i=0;i<rutaDijkstra.size();i++){
            if(i>0){
                textoRuta+=" -> ";
            }
            textoRuta+=to_string(rutaDijkstra[i]);
        }
    }
    texto.setFillColor(sf::Color::Cyan);
    texto.setString(textoRuta);
    texto.setPosition({940.f,240.f});
    ventana.draw(texto);
}
void Hud::actualizarInventario(const Inventario& inventario){
    tarjetaAzul=inventario.obtenerCantidad(TipoAcceso::TARJETA_AZUL);
    tarjetaRoja=inventario.obtenerCantidad(TipoAcceso::TARJETA_ROJA);
    herramientas=inventario.obtenerCantidad(TipoAcceso::HERRAMIENTA);
    energia=inventario.obtenerCantidad(TipoAcceso::ENERGIA);
}
void Hud::actualizarJugador(const Jugador& jugador){
    vidas=jugador.obtenerVidas();
    zonaActual=jugador.obtenerZona();
    actualizarInventario(jugador.obtenerInventario());
    if(!jugador.estaVivo()){
        estadoJugador="Sin vidas";
    }
    else if(jugador.estaInvulnerable()){
        estadoJugador="Invulnerable";
    }
    else{
        estadoJugador="Normal";
    }
}
void Hud::actualizarObjetivos(const PanelSistemas& sistemas){
    generadorListo=sistemas.generadorRepearado();
    servidoresListos=sistemas.servidoresReparados();
    ventilacionLista=sistemas.ventilacionReparada();
    protocoloListo=sistemas.protocoloActivado();
}
void Hud::establecerAlerta(string nuevaAlerta){
    alerta=nuevaAlerta;
}
void Hud::actualizarRutaDijkstra(const vector<int>& ruta){
    rutaDijkstra=ruta;
}