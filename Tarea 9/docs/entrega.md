# Guía de entrega - Tarea 9

## Contenido entregado

- Código fuente en C para Ping Pong y Ajedrez.
- Interfaz TUI con `ncurses` en ambos programas.
- Documentación OpenSpec completa para ambos cambios (`proposal`, `specs`, `design`, `tasks`).
- README y documentación técnica por proyecto.

## Checklist antes de entregar

- [ ] Compilar `ping-pong` con `make`.
- [ ] Compilar `ajedrez` con `make`.
- [ ] Ejecutar pruebas manuales básicas (controles, reglas, salida limpia).
- [ ] Verificar que `openspec/` esté incluido en el commit.
- [ ] Grabar video 1 (Ping Pong, máx. 10 min).
- [ ] Grabar video 2 (Ajedrez, máx. 10 min).
- [ ] Subir videos a YouTube (pueden ser no listados).
- [ ] Pegar enlaces en esta sección y en el canal indicado.

## Enlaces de YouTube

- Video 1 - Ping Pong: _PENDIENTE_
- Video 2 - Ajedrez: _PENDIENTE_

## Guion sugerido Video 1 - Ping Pong (<= 10 min)

1. **Intro (0:30)**: objetivo, tecnologías (C, ncurses, OpenSpec).
2. **Estructura (2:00)**: carpetas, `main.c`, `game.c/h`, Makefile, OpenSpec.
3. **OpenSpec (1:30)**: proposal/specs/design/tasks, cómo guiaron la implementación.
4. **Funcionamiento (4:00)**: compilar, ejecutar, controles, puntuación, pausa, victoria.
5. **Cierre (1:00)**: limitaciones y posibles mejoras.

## Guion sugerido Video 2 - Ajedrez (<= 10 min)

1. **Intro (0:30)**: objetivo y alcance.
2. **Estructura (2:00)**: separación motor/UI, archivos principales.
3. **OpenSpec y reglas (2:00)**: requisitos clave (jaque, mate, enroque, etc.).
4. **Demostración (4:00)**: compilar, ejecutar, movimientos legales/ilegales, jaque/mate, promoción.
5. **Cierre (0:30)**: conclusiones.

## Comandos útiles

```bash
# Ping Pong
cd ping-pong && make && ./ping_pong

# Ajedrez
cd ajedrez && make && ./ajedrez
```
