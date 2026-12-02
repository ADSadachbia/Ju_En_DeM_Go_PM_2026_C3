# Spec Delta

## Purpose

Define la interfaz de terminal y los controles de usuario para jugar Ping Pong de forma clara e interactiva.

## ADDED Requirements

### Requirement: Renderizado TUI del juego
El sistema SHALL renderizar en terminal la cancha, paletas, pelota, marcador y estado actual usando `ncurses`.

#### Scenario: Pantalla actualizada
- **WHEN** el estado del juego cambia durante un ciclo de juego
- **THEN** la interfaz refleja el nuevo estado sin artefactos visibles graves

### Requirement: Controles de juego
El sistema SHALL aceptar controles de teclado para jugador izquierdo, jugador derecho, pausa, reinicio y salida.

#### Scenario: Pausa y reanudación
- **WHEN** el usuario presiona la tecla de pausa
- **THEN** el juego alterna entre estado pausado y en ejecución

### Requirement: Información de ayuda en pantalla
El sistema SHALL mostrar instrucciones básicas de controles durante la ejecución.

#### Scenario: Usuario consulta controles
- **WHEN** la partida está en pantalla
- **THEN** el usuario puede ver las teclas disponibles para jugar y gestionar la partida

### Requirement: Finalización controlada
El sistema SHALL permitir salir del programa liberando correctamente los recursos de `ncurses`.

#### Scenario: Salida del usuario
- **WHEN** el usuario presiona la tecla de salida
- **THEN** el programa termina y restaura el estado normal de la terminal
