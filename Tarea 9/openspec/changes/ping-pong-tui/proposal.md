# Proposal

## Why

La Tarea 9 requiere implementar un juego clásico como programa en C con interfaz de terminal, acompañado de documentación formal. Usar OpenSpec permite definir el comportamiento esperado antes de codificar y dejar evidencia trazable del desarrollo.

## What Changes

- Crear un juego de Ping Pong jugable en terminal, escrito en C.
- Implementar una interfaz TUI con `ncurses` para renderizar cancha, paletas, pelota, marcador y estados de juego.
- Agregar controles de teclado para dos jugadores, pausa, reinicio y salida.
- Incluir lógica de colisiones, rebotes, puntuación y condición de victoria.
- Documentar el cambio con artefactos OpenSpec y documentación del proyecto.

## Capabilities

### New Capabilities
- `ping-pong-gameplay`: Reglas y comportamiento jugable del Ping Pong, incluyendo movimiento, colisiones, puntuación y fin de partida.
- `ping-pong-tui`: Presentación en terminal y controles de usuario para la experiencia interactiva del juego.

### Modified Capabilities
- Ninguna.

## Impact

- Código nuevo en `ping-pong/` (fuentes C, Makefile y documentación).
- Dependencia de compilación/ejecución: `ncursesw` (headers incluidos en `vendor/ncurses` como respaldo).
- Artefactos OpenSpec en `openspec/changes/ping-pong-tui/`.
