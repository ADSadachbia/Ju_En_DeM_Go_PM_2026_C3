# Arquitectura - Ping Pong TUI

## Objetivo
Implementar un juego de Ping Pong para dos jugadores en terminal usando C y ncurses.

## Módulos

- `main.c`: inicializa ncurses, valida tamaño de terminal, ejecuta bucle principal y temporización.
- `game.c`: contiene la lógica del juego (estado, entrada, actualización, colisiones, puntuación, renderizado).
- `game.h`: define estructuras (`Game`, `Paddle`, `Ball`) y API del módulo de juego.

## Flujo de ejecución

1. Inicializar ncurses en modo no bloqueante.
2. Crear estado inicial del juego.
3. En cada tick:
   - leer input no bloqueante,
   - actualizar física/estado,
   - dibujar frame,
   - dormir ~50ms.
4. Al salir, cerrar ncurses con `endwin()`.

## Decisiones clave

- **ncursesw**: renderizado TUI y lectura de teclado.
- **Bucle por ticks**: simple y suficiente para la dinámica del juego.
- **Constantes configurables**: `WIN_SCORE`, tamaño de paleta, tick.
- **Headers vendor**: `../vendor/ncurses` para facilitar compilación en entornos sin headers instalados.

## Compilación

El `Makefile` usa:

- `CFLAGS`: `-Wall -Wextra -std=c11 -I../vendor/ncurses -I../vendor/ncurses/ncursesw`
- `LDFLAGS`: `-l:libncursesw.so.6 -l:libtinfo.so.6` (ajustable según sistema)

## Pruebas manuales sugeridas

- Movimiento de ambas paletas dentro de límites.
- Rebote en bordes y paletas.
- Puntuación al salir la pelota por laterales.
- Pausa/reinicio/salida.
- Mensaje de victoria al llegar a 5 puntos.
