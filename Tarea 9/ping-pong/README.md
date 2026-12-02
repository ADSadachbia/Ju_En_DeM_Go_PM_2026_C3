# Ping Pong TUI (C + ncurses)

Juego de Ping Pong para dos jugadores en terminal, desarrollado en C con `ncurses`.

## Requisitos

- Linux
- `gcc` y `make`
- Librería `ncursesw` (el proyecto incluye headers en `../vendor/ncurses` como respaldo)

## Compilar

```bash
cd ping-pong
make
```

## Ejecutar

```bash
./ping_pong
```

O directamente:

```bash
make run
```

## Controles

- Jugador izquierdo: `W` (arriba), `S` (abajo)
- Jugador derecho: `Flecha arriba`, `Flecha abajo`
- `P`: pausar/reanudar
- `R`: reiniciar partida
- `Q`: salir

## Reglas

- La pelota rebota en bordes superior/inferior y en paletas.
- Si la pelota sale por un lateral, anota punto el jugador contrario.
- Gana el primero en llegar a 5 puntos.

## Estructura

- `src/main.c`: inicialización ncurses y bucle principal.
- `src/game.c`: lógica de juego, colisiones, puntuación y renderizado.
- `src/game.h`: estructuras y constantes.
- `docs/`: documentación técnica.
