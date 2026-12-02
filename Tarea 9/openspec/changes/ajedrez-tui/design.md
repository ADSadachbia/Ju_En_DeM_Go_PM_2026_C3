# Design

## Context

Segundo programa de la Tarea 9: ajedrez para dos jugadores en terminal Linux con C y `ncurses`. Ver `proposal.md` para motivación. La complejidad principal está en la validación de reglas y en una TUI clara para selección de movimientos.

## Goals / Non-Goals

**Goals:**
- Implementar un motor de reglas suficiente para partida local completa: movimientos legales, jaque, mate, ahogado y reglas especiales.
- Proveer una TUI usable con teclado, resaltado de selección y mensajes de estado.
- Mantener código modular: motor de reglas separado de renderizado/input.

**Non-Goals:**
- IA, reloj de ajedrez, red, PGN/FEN completo.
- Motor de análisis o fuerza de juego.
- Soporte para variantes distintas del ajedrez estándar.

## Decisions

- **Representación por tablero 8x8 y lista de piezas implícita**: matriz simple de celdas con tipo/color; facilita validación y renderizado. Alternativa: bitboards; se descartó por complejidad para el alcance académico.
- **Validación en dos fases**: generar/validar movimiento por pieza y luego verificar que no deja al propio rey en jaque. Alternativa: validación ad-hoc; más propensa a errores en jaque/enroque.
- **Entrada por cursor o coordenadas**: selección de casilla origen/destino con flechas + Enter, y opción de entrada algebraica básica si es simple; priorizar cursor para TUI. Alternativa: solo texto; menos usable.
- **Reglas especiales incluidas**: promoción, enroque, al paso, por ser parte esperada de ajedrez completo. Se implementarán con estado explícito (derechos de enroque, casilla al paso).
- **ncurses con fallback de headers**: igual estrategia que Ping Pong.

## Risks / Trade-offs

- [Errores en reglas especiales] → Casos de prueba manuales documentados y funciones de validación aisladas.
- [Complejidad de código en C] → Modularizar en archivos `board`, `rules`, `ui`, `main`.
- [Input limitado en algunas terminales] → Controles alternativos y ayuda en pantalla.

## Migration Plan

No aplica. Rollback: remover `ajedrez/` y change OpenSpec asociado.

## Open Questions

- Ninguna bloqueante; la promoción se resolverá con selección por teclado en un mini prompt TUI.
