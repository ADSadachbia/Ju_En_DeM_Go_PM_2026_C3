# Tarea 9 - Ping Pong y Ajedrez en C (TUI)

Este repositorio contiene la entrega de la Tarea 9:

1. **Ping Pong** en C con interfaz TUI (`ncurses`).
2. **Ajedrez** en C con interfaz TUI (`ncurses`).
3. Documentación OpenSpec para ambos cambios.

## Estructura

```text
.
├── openspec/                  # Documentación y artefactos OpenSpec
│   ├── config.yaml
│   ├── changes/
│   │   ├── ping-pong-tui/
│   │   └── ajedrez-tui/
│   └── specs/
├── ping-pong/                 # Juego 1
│   ├── src/
│   ├── docs/
│   ├── Makefile
│   └── README.md
├── ajedrez/                   # Juego 2
│   ├── src/
│   ├── docs/
│   ├── Makefile
│   └── README.md
├── vendor/
│   └── ncurses/               # Headers ncurses de respaldo para compilación
└── docs/
    └── entrega.md             # Guía de entrega y guion para videos
```

## Requisitos

- Linux
- `gcc`
- `make`
- Librería `ncursesw` en tiempo de enlace/ejecución

> Nota: se incluyen headers en `vendor/ncurses` como respaldo de compilación. En sistemas donde falten librerías de desarrollo, puede requerirse instalar `libncurses-dev` / `libncursesw`.

## Compilación

### Ping Pong

```bash
cd ping-pong
make
./ping_pong
```

### Ajedrez

```bash
cd ajedrez
make
./ajedrez
```

## OpenSpec

Los artefactos de cada cambio están en:

- `openspec/changes/ping-pong-tui/` - proposal, specs, design, tasks
- `openspec/changes/ajedrez-tui/` - proposal, specs, design, tasks

## Videos

La tarea solicita dos videos (máx. 10 min c/u) explicando estructura y funcionamiento de los programas. Ver `docs/entrega.md` para guion sugerido y checklist. Los enlaces de YouTube deben agregarse ahí antes de la entrega final.
