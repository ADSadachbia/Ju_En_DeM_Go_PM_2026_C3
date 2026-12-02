# Proposal

## Why

La Tarea 9 requiere un segundo programa en C con interfaz TUI: un juego de ajedrez. Se necesita una especificación clara para acotar reglas, interacción y criterios de entrega, evitando ambigüedad durante la implementación.

## What Changes

- Crear un juego de ajedrez para dos jugadores en terminal, escrito en C.
- Implementar una interfaz TUI con `ncurses` para tablero, piezas, turno, mensajes y selección de movimientos.
- Implementar validación de movimientos legales básicos por pieza, captura, turnos y detección de jaque/jaque mate/ahogado.
- Incluir soporte para promoción de peón, enroque y captura al paso.
- Documentar el cambio con artefactos OpenSpec y documentación del proyecto.

## Capabilities

### New Capabilities
- `chess-rules-engine`: Reglas del ajedrez, generación/validación de movimientos legales, estados de jaque, mate y empate básico.
- `chess-tui`: Representación del tablero en terminal, entrada de usuario y flujo de partida para dos jugadores.

### Modified Capabilities
- Ninguna.

## Impact

- Código nuevo en `ajedrez/` (fuentes C, Makefile y documentación).
- Dependencia de compilación/ejecución: `ncursesw` (headers incluidos en `vendor/ncurses` como respaldo).
- Artefactos OpenSpec en `openspec/changes/ajedrez-tui/`.
