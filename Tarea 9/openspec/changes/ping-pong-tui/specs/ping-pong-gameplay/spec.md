# Spec Delta

## Purpose

Define las reglas y el comportamiento jugable del Ping Pong para garantizar una partida consistente y verificable.

## ADDED Requirements

### Requirement: Estado inicial de la partida
El sistema SHALL iniciar una partida con dos paletas, una pelota centrada, marcador en cero y estado de juego en ejecución.

#### Scenario: Inicio de partida
- **WHEN** el usuario inicia el programa
- **THEN** el juego muestra el campo con paletas, pelota y marcador 0-0

### Requirement: Movimiento de paletas
El sistema SHALL permitir mover la paleta izquierda y derecha verticalmente dentro de los límites de la cancha.

#### Scenario: Movimiento válido
- **WHEN** un jugador presiona la tecla de movimiento asignada
- **THEN** la paleta se desplaza en la dirección indicada sin salir de la cancha

### Requirement: Movimiento y rebote de pelota
El sistema SHALL mover la pelota continuamente y SHALL invertir su trayectoria al colisionar con bordes superior/inferior o con una paleta.

#### Scenario: Colisión con paleta
- **WHEN** la pelota colisiona con una paleta
- **THEN** la pelota rebota hacia el lado contrario manteniendo el juego activo

### Requirement: Puntuación y reinicio de saque
El sistema SHALL otorgar un punto al jugador contrario cuando la pelota cruza el límite lateral y SHALL reiniciar la pelota al centro.

#### Scenario: Punto anotado
- **WHEN** la pelota sale por el lado derecho
- **THEN** el marcador del jugador izquierdo incrementa en 1 y la pelota reaparece al centro

### Requirement: Condición de victoria
El sistema SHALL finalizar la partida cuando un jugador alcanza el puntaje objetivo configurado.

#### Scenario: Jugador gana la partida
- **WHEN** un jugador alcanza 5 puntos
- **THEN** el juego muestra un mensaje de victoria y detiene la simulación hasta reinicio o salida
