# Spec Delta

## Purpose

Define las reglas del motor de ajedrez para validar movimientos y determinar el estado de la partida de forma correcta.

## ADDED Requirements

### Requirement: Inicialización de tablero estándar
El sistema SHALL iniciar la partida con la disposición estándar de ajedrez, turno de blancas y estado activo.

#### Scenario: Inicio de partida
- **WHEN** se crea una nueva partida
- **THEN** todas las piezas están en sus posiciones iniciales y el turno es de blancas

### Requirement: Validación de movimientos por pieza
El sistema SHALL permitir únicamente movimientos legales según el tipo de pieza, el tablero y las piezas presentes.

#### Scenario: Movimiento ilegal rechazado
- **WHEN** un jugador intenta mover una pieza a una casilla no permitida por sus reglas
- **THEN** el sistema rechaza el movimiento y mantiene el estado anterior

### Requirement: Captura y turnos alternados
El sistema SHALL aplicar capturas válidas y SHALL alternar el turno tras un movimiento legal.

#### Scenario: Captura válida
- **WHEN** un jugador mueve una pieza a una casilla ocupada por una pieza rival según reglas
- **THEN** la pieza rival se retira del tablero y el turno pasa al otro jugador

### Requirement: Detección de jaque
El sistema SHALL detectar cuando el rey del jugador en turno queda en jaque y SHALL impedir movimientos que lo dejen en jaque.

#### Scenario: Movimiento que deja al rey en jaque
- **WHEN** un jugador intenta un movimiento que expone su propio rey a ataque
- **THEN** el sistema lo marca como ilegal y no lo aplica

### Requirement: Estados de fin de partida
El sistema SHALL identificar jaque mate y ahogado para finalizar o bloquear la partida según corresponda.

#### Scenario: Jaque mate
- **WHEN** el rey en turno está en jaque y no existe ningún movimiento legal
- **THEN** el sistema declara jaque mate y ganador al oponente

### Requirement: Reglas especiales
El sistema SHALL soportar promoción de peón, enroque y captura al paso cuando las condiciones legales se cumplen.

#### Scenario: Promoción de peón
- **WHEN** un peón alcanza la última fila mediante un movimiento legal
- **THEN** el sistema lo promueve a la pieza seleccionada permitida
