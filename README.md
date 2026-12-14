# Escape del laboratorio
Proyecto Final **Estructura de datos II** y **Programacion II**
Universidad Autonoma de Aguascalientes

Juego Escape de laboratorio
videojuego 2d Top-Down en tiempo real
desarrolado en CC++17 Y SMFL 3.0.2

## Descripcion del juego
-Objetivo-
Te encuentras encerrado en un laboratorio en alerta.
Cuentas con 180s y 3 vidas para lograrlo


-Para desbloquear la salida final debes:
1. Explorar las 10 zonas del laboratorio buscando tarjetas y objetos.
2. Reparar los 3 sistemas (Generador, Servidores y Ventilacion).
3. Evadir o aturdir a los robots que patrullan el laboratorio. 
4. LLegar al Hangar(zona 9) antes de que se agote el tiempo.


-Controles-
- **[W/A/S/D]** o **[FLECHAS]** : Movimiento del personaje
- **[E]** : Recoger
- **[F]** : Abrir o Reparar
- **[M]** : Curarse
- **[Q]** : Pulso Electromagnetico
- **[H]** : Abrir/Cerrar Ayuda
- **[R]** : Reiniciar la partida
- **[ESC]** : Volver al menu/ salir del juego

## Compilacion y ejecucion

### Comando de compilcaion

```
g++ -std=c++17 -Wall -Wextra src/main.cpp src/logica/Grafo.cpp src/logica/Laboratorio.cpp src/logica/Jugador.cpp src/logica/Objeto.cpp src/logica/Inventario.cpp src/logica/ObjetosEnZonas.cpp src/logica/Mecanismo.cpp src/logica/TerminalBase.cpp src/logica/PanelSistemas.cpp src/logica/Alerta.cpp src/logica/MonticuloAlerta.cpp src/logica/Robot.cpp src/logica/SistemaSeguridad.cpp src/graficos/RenderMapa.cpp src/graficos/RenderEntidades.cpp src/graficos/Hud.cpp -o EscapeLaboratorio.exe -lsfml-graphics -lsfml-window -lsfml-system
```

### Ejecucion

```
.\EscapeLaboratorio.exe
```