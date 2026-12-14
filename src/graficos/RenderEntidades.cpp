#include "RenderEntidades.h"
#include <iomanip>
#include <sstream>

namespace {
    constexpr float INTERVALO_PARPADEO = 0.10f;
}

RenderEntidades::RenderEntidades() //CONSTRUCTOR
    : tStun(0.0f), //Temporizador del Parpadeo
      vPl(true),//El jugador es visible?
      lFuente(false), //La fuente fue cargada?
      txPlLoad(false), //La textura del Jugador esta cargada?
      txRobotPatrolLoad(false), //Textura de Robot Patrulla?
      txRobotChaseLoad(false), //Textura de Robot Persecucion?
      txRobotStunLoad(false), //Textura de Robot Aturdido?
     
      txObFreeLoad(false), //Textura de item Libre?
      txObBlueCLoad(false), //Textura de item Tarjeta Azul?
      txObRedCLoad(false), //Textura de item Tarjeta Roja?
      txObToolLoad(false), //Textura de item Herramienta?
      txObEnLoad(false), //Textura de item Energia?
      txObExitLoad(false) //Textura de item salida?
    {}

bool RenderEntidades::loadFont(const std::string& rutaFuente){ //Verifica la apertura de FOnt
    //objeto a partir de una direccion
    lFuente = fuente.openFromFile(rutaFuente);
    return lFuente;
}

bool RenderEntidades::loadTxPersonajes(
    const std::string& rPlayer, //Direccion del png Jugador
    const std::string& rRobotPatrol, //Direccion del png Robot Patrulla
    const std::string& rRobotChase, //Direccion del png Robot Persecucion
    const std::string& rRobotStun //Direccion del png Robot Aturdido
) {
    txPlLoad = txPl.loadFromFile(rPlayer);
    txRobotPatrolLoad = !rRobotPatrol.empty() && txRobotPatrol.loadFromFile(rRobotPatrol);
    txRobotChaseLoad = !rRobotPatrol.empty() && txRobotChase.loadFromFile(rRobotChase);
    txRobotStunLoad= !rRobotPatrol.empty() && txRobotStun.loadFromFile(rRobotStun);

    return txPlLoad && txRobotPatrolLoad && txRobotChaseLoad && txRobotStunLoad;
    //RETORNA VERDADERO SI TODAS LAS TEXTURAS CARGARON CORRECTAMENTE
}

bool RenderEntidades::loadTxItems(
    const std::string& rItemBlueC,
    const std::string& rItemRedC,
    const std::string& rItemTool,
    const std::string& rItemEnergy,
    const std::string& rItemExit,
    const std::string& rItemFree
) {
    txObFreeLoad = !rItemFree.empty() && txObFree.loadFromFile(rItemFree); //Revisamos que carge item libre
    txObBlueCLoad = !rItemBlueC.empty() && txObBlueC.loadFromFile(rItemBlueC); //Revisamos que carge tarjeta azul
    txObRedCLoad= !rItemRedC.empty() && txObRedC.loadFromFile(rItemRedC); //Revisamos que carge tarjeta roja
    txObToolLoad = !rItemTool.empty() && txObTool.loadFromFile(rItemTool); //Revisamos que carge Herramienta
    txObEnLoad = !rItemEnergy.empty() && txObEn.loadFromFile(rItemEnergy); //Revisamos que carge Energia
    txObExitLoad = !rItemExit.empty() && txObExit.loadFromFile(rItemExit); //Revisamos que carge Salida

     
    return txObFreeLoad && txObBlueCLoad && txObRedCLoad && txObToolLoad && txObEnLoad && txObExitLoad; 
    //VERDADERO SI SE CARGAN TODAS LAS TEXTURAS
}

void RenderEntidades::scaleAndCenter(sf::Sprite& sprite,const sf::Texture& textura, float radio) const {
    //Toma la textura del Personaje, lo centra y lo escala (le da un tamaño acorde) dependiendo del radio
    
    sf::Vector2u tam = textura.getSize();
    if (tam.x == 0 || tam.y == 0) {
        return;
    }

    float diametroDeseado = radio * 3.4f;
    float escalaX = diametroDeseado / static_cast<float>(tam.x);
    float escalaY = diametroDeseado / static_cast<float>(tam.y);

    sprite.setOrigin(sf::Vector2f{
        static_cast<float>(tam.x) * 0.5f,
        static_cast<float>(tam.y) * 0.5f
    });
    sprite.setScale(sf::Vector2f{escalaX, escalaY});
}

sf::Color RenderEntidades::colorOb(TipoAcceso tipo) const {
    switch (tipo) {
        case TipoAcceso::TARJETA_AZUL:
            return sf::Color(70, 160, 255);
        case TipoAcceso::TARJETA_ROJA:
            return sf::Color(235, 75, 75);
        case TipoAcceso::HERRAMIENTA:
            return sf::Color(245, 195, 65);
        case TipoAcceso::ENERGIA:
            return sf::Color(90, 230, 140);
        case TipoAcceso::SALIDA:
            return sf::Color(185, 110, 255);
        case TipoAcceso::LIBRE:
        default:
            return sf::Color(210, 215, 225);
    }
}

const sf::Texture* RenderEntidades::txTipoObjeto(TipoAcceso tipo)const{
    //Retorna un puntero a la imagen png utilizada para saber si carga o colorea
    switch (tipo) {
        case TipoAcceso::TARJETA_AZUL:
            return txObBlueCLoad ? &txObBlueC : nullptr;
        case TipoAcceso::TARJETA_ROJA:
            return txObRedCLoad ? &txObRedC : nullptr;
        case TipoAcceso::HERRAMIENTA:
            return txObToolLoad ? &txObTool : nullptr;
        case TipoAcceso::ENERGIA:
            return txObEnLoad ? &txObEn : nullptr;
        case TipoAcceso::SALIDA:
            return txObExitLoad ? &txObExit : nullptr;
        case TipoAcceso::LIBRE:
        default:
            return txObFreeLoad ? &txObFree : nullptr;
    }
}

sf::Color RenderEntidades::colorSRobot(EstadoRobot estado) const{ //Asigna un color dependiendo el estado del Robot
    switch (estado) {
        case EstadoRobot::PERSECUCION:
            return sf::Color(225, 45, 45);
        case EstadoRobot::ATURDIDO:
            return sf::Color(135, 140, 148);
        case EstadoRobot::PATRULLA:
        default:
            return sf::Color(255, 135, 20);
    }
}

void RenderEntidades::parpadeo(float deltaTime, const Jugador& jugador){ //FUNCION DE PARPADEO ==================================================
    if (deltaTime <= 0.0f) {
        return;
    }

    if (jugador.estaInvulnerable()) {
        tStun += deltaTime;
        if (tStun >= INTERVALO_PARPADEO) {
            tStun = 0.0f;
            vPl = !vPl;
        }
    } else {
        tStun = 0.0f;
        vPl = true;
    }
}

 void RenderEntidades::dibujar(sf::RenderWindow &ventana, const Jugador &player, //DIBUJA TODAS LAS COSAS EN PANTALLA
    const std::vector<Objeto> &objetos, const std::vector<Robot> &robots){
    
    //1.DIBUJAR OBJETOS ======================================================
    for (const Objeto &ob : objetos){
        if(!ob.yarecogido()){
            float r = ob.obtenerRadio();
            sf::Vector2f pos{ob.obtenerX(), ob.obtenerY()};
            const sf::Texture* texOb = txTipoObjeto(ob.obtenerTipo());

            if(texOb != nullptr){
                sf::Sprite spriteOb(*texOb);
                scaleAndCenter(spriteOb, *texOb, r);
                spriteOb.setPosition(pos);
                ventana.draw(spriteOb);
            }else{
                sf::CircleShape figOb(r);
                figOb.setOrigin(sf::Vector2f{r,r});
                figOb.setPosition(pos);
                figOb.setFillColor(colorOb(ob.obtenerTipo()));
                figOb.setOutlineThickness(1.5f);
                figOb.setOutlineColor(sf::Color(20, 24, 30));
                ventana.draw(figOb);
            }
        }
    }

    //2.DIBUJAR PERSONAJE ======================================================
    if(player.estaVivo() && (!player.estaInvulnerable() || vPl)){
        float r = player.obtenerRadio();
        sf::Vector2f pos{player.obtenerX(), player.obtenerY()};
        
        if(txPlLoad){
            sf::CircleShape basePl(r * 1.15f);
            basePl.setOrigin(sf::Vector2f{r * 1.15f, r * 1.15f});
            basePl.setPosition(pos);
            basePl.setFillColor(sf::Color(22, 24, 30, 185));
            basePl.setOutlineThickness(2.0f);
            basePl.setOutlineColor(sf::Color(235, 245, 160));
            ventana.draw(basePl);//contorno del personaje
            sf::Sprite spritePl(txPl);
            scaleAndCenter(spritePl, txPl, r);
            spritePl.setPosition(pos);
            ventana.draw(spritePl);
        }else{
            sf::CircleShape figPl(r);
            figPl.setOrigin(sf::Vector2f{r, r});
            figPl.setPosition(pos);
            figPl.setFillColor(sf::Color(65, 210, 255));
            figPl.setOutlineThickness(2.0f);
            figPl.setOutlineColor(sf::Color::White);
            ventana.draw(figPl);
        }
    }
    
    //3.DIBUJAR ROBOTS ======================================================
    for (const Robot &robot : robots){
        float r = robot.obtenerRadio();
        EstadoRobot estado = robot.obtenerEstado();
        sf::Vector2f pos{robot.obtenerX(), robot.obtenerY()};

        const sf::Texture *txActive = nullptr;
        if(estado == EstadoRobot::PATRULLA && txRobotPatrolLoad){
            txActive = &txRobotPatrol;
        }else if(estado == EstadoRobot::PERSECUCION && txRobotChaseLoad){
            txActive = &txRobotChase;
        }else if(estado == EstadoRobot::ATURDIDO && txRobotStunLoad){
            txActive = &txRobotStun;
        }

        if(txActive != nullptr){
            sf::Sprite spriteRobot(*txActive);
            scaleAndCenter(spriteRobot, *txActive, r);
            spriteRobot.setPosition(pos);
            ventana.draw(spriteRobot);
        }else{
            sf::CircleShape figRobot(r);
            figRobot.setOrigin(sf::Vector2f{r,r});
            figRobot.setPosition(pos);
            figRobot.setFillColor(colorSRobot(estado));
            figRobot.setOutlineThickness(2.0f);
            figRobot.setOutlineColor(sf::Color(25,25,25));
            ventana.draw(figRobot);
        }

        if(estado == EstadoRobot::ATURDIDO && lFuente){
            float restante = robot.obtenerTiempoAturdido();
            
            if(restante< 0.0f) restante = 0.0f;
            
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(1) << restante << "s";

            sf::Text textoTimer(fuente);
            textoTimer.setString(oss.str());
            textoTimer.setCharacterSize(13);
            textoTimer.setFillColor(sf::Color::White);
            textoTimer.setOutlineThickness(1.5f);

            sf::FloatRect bounds = textoTimer.getLocalBounds();
            textoTimer.setOrigin(sf::Vector2f{
                bounds.position.x + bounds.size.x * 0.5f,
                bounds.position.y + bounds.size.y
            });

            textoTimer.setPosition(sf::Vector2f{pos.x, pos.y - r - 4.0f});
            ventana.draw(textoTimer);

        }

    }
}
