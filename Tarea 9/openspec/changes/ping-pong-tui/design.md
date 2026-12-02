# Design

## Context

Proyecto académico en C para Linux, ejecutado en terminal. La propuesta define un Ping Pong para dos jugadores; este diseño detalla la estructura técnica y las decisiones de implementación. Ver `proposal.md` para motivación y alcance.

Restricciones: usar `ncurses`, compilar con `gcc`/Makefile, incluir respaldo de headers en `vendor/ncurses`, y mantener artefactos OpenSpec en git.

## Goals / Non-Goals

**Goals:**
- Implementar un bucle de juego determinista con entrada no bloqueante.
- Separar lógica de juego, renderizado TUI y entrada para facilitar pruebas manuales y explicación.
- Mantener compilación simple en Linux con dependencias mínimas.

**Non-Goals:**
- IA para jugar contra la computadora.
- Sonido, red o modo multijugador remoto.
- Física avanzada de efectos/spin.

## Decisions

- **ncursesw para TUI**: Permite control de pantalla, colores y entrada por teclado en terminal. Alternativa considerada: ANSI escape codes manuales; se descartó por mayor complejidad de manejo de input/compatibilidad.
- **Bucle fijo por ticks con `nodelay`**: Simplifica actualización de movimiento y rebote. Alternativa: multihilo; se descartó por complejidad innecesaria para el alcance.
- **Estructuras simples en C**: `Game`, `Paddle`, `Ball` con funciones puras para actualización/colisión. Alternativa: motor externo; no aplica por requisitos académicos.
- **Puntaje objetivo 5**: Valor claro para condición de victoria. Configurable por constante para ajuste rápido.
- **Makefile con flags de include fallback**: `-I../vendor/ncurses -I../vendor/ncurses/ncursesw` y enlace `-lncursesw` para usar headers locales si faltan en sistema.

## Risks / Trade-offs

- [Dependencia ncurses no instalada en runtime/headers de sistema] → Incluir headers en `vendor/ncurses` y documentar instalación de librería.
- [Parpadeo en terminales lentas] → Usar `erase`/`refresh` controlado y dibujado mínimo.
- [Controles simultáneos limitados por terminal] → Diseño para dos jugadores en un teclado, aceptando limitación de hardware/TTY.

## Migration Plan

No aplica migración de datos. Entrega como código fuente nuevo con Makefile. Rollback: eliminar directorio `ping-pong/` y el change OpenSpec si no se desea.

## Open Questions

- Ninguna que bloquee la implementación; el tamaño de cancha se adaptará a la ventana actual con mínimos razonables.
