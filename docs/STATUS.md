# STATUS (actualizar al final de cada fase)
Fase 0: cubo girando a 30fps, overclock 333MHz, barra de fps (verde >=29fps, 8px por fps).
Hecho: Makefile, CI, core/main.c, gfx (init, camara, mesh, fog, rect, set_fps), input (analogico+deadzone).
API real: ver docs/CONTRACT.md. Culling desactivado (activar en Fase 1).
Pendiente: gfx_hud_text (fuente bitmap), texturas (.ptex), player, combat, boss, world.
Control: X acelera el giro. Salir: boton HOME.
