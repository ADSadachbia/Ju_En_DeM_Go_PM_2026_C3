# Ajedrez TUI (C + ncurses)

Juego de ajedrez para dos jugadores en terminal, desarrollado en C con `ncurses`.

## Requisitos

- Linux
- `gcc` y `make`
- Librería `ncursesw` (headers de respaldo en `../vendor/ncurses`)

## Compilar

```bash
cd ajedrez
make
```

## Ejecutar

```bash
./ajedrez
```

## Controles

- Flechas: mover cursor
- `Enter` o `Espacio`: seleccionar pieza / seleccionar destino
- `N`: nueva partida
- `Q`: salir
- Promoción: al coronar, el juego solicita `q/r/b/n` (reina/torre/alfil/caballo)

## Reglas implementadas

- Movimientos legales por pieza
- Turnos alternados y capturas
- Jaque, jaque mate y ahogado
- Enroque, captura al paso y promoción

## Estructura

- `src/chess.c/h`: motor de reglas y estado.
- `src/ui.c/h`: interfaz ncurses e interacción.
- `src/main.c`: punto de entrada.
- `docs/`: documentación técnica.
