# Spec Delta

## Purpose

Define la interfaz de terminal y la interacción de usuario para jugar ajedrez entre dos personas en la misma consola.

## ADDED Requirements

### Requirement: Renderizado de tablero y piezas
El sistema SHALL mostrar en TUI un tablero 8x8 con piezas, coordenadas visibles y turno actual.

#### Scenario: Visualización de estado
- **WHEN** la partida está en curso
- **THEN** el usuario ve el tablero actualizado, el turno y el estado relevante de la partida

### Requirement: Selección y ejecución de movimientos
El sistema SHALL permitir seleccionar origen y destino mediante teclado y SHALL mostrar retroalimentación ante movimientos inválidos.

#### Scenario: Movimiento inválido
- **WHEN** el usuario selecciona un destino ilegal
- **THEN** la interfaz muestra un mensaje de error y permite intentar otro movimiento

### Requirement: Indicadores de estado de juego
El sistema SHALL mostrar indicadores de jaque, jaque mate, ahogado y promoción pendiente.

#### Scenario: Rey en jaque
- **WHEN** el motor detecta jaque sobre el jugador en turno
- **THEN** la interfaz muestra claramente el estado de jaque

### Requirement: Controles de sesión
El sistema SHALL proporcionar controles para nueva partida, ayuda y salida, restaurando la terminal al finalizar.

#### Scenario: Salida del programa
- **WHEN** el usuario solicita salir
- **THEN** el programa cierra la interfaz ncurses y vuelve al estado normal de la terminal
