# Arquitectura - Ajedrez TUI

## Módulos

- `chess.c/h`: modelo de tablero, validación de movimientos, jaque/mate/ahogado, reglas especiales.
- `ui.c/h`: renderizado del tablero con ncurses, cursor, selección, mensajes y prompts.
- `main.c`: inicializa juego/UI y ejecuta bucle.

## Representación

- Tablero 8x8 de `Piece {type, color, has_moved}`.
- Estado global `Game`: turno, tablero, en passant, derechos de enroque, estado final.

## Validación de movimientos

1. Validación pseudo-legal por tipo de pieza (incluye enroque, al paso, promoción).
2. Aplicación en copia del estado.
3. Rechazo si el propio rey queda en jaque.

## UI

- Cursor con flechas y selección con Enter/Espacio.
- Mensajes de estado: turno, jaque, error, mate/ahogado.
- Promoción por prompt en terminal.

## Limitaciones conocidas

- Sin reloj, historial PGN/FEN, ni IA.
- Promoción solicitada por teclado en prompt simple (default reina si entrada no válida en flujo normal).
