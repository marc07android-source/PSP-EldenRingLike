# STATUS (actualizar al final de cada fase)
Fase 0: OK (CI verde, 30fps, overclock 333MHz).
Fase 1: suelo 160x160m, jugador (caja+nariz), camara orbital + lock-on, correr/sprint/esquiva con i-frames, stamina, niebla.
Fase 1b (en prueba): texto en HUD (font8x8), suelo TEXTURIZADO con textura procedural 64x64 (prueba del pipeline de texturas),
  loaders pmesh/ptex (core/assets), herramientas tools/obj2pmesh.py y tools/png2ptex.py (verificadas en PC).
Headers de combate definidos (src/combat/combat.h, attack.h); implementacion pendiente (.c) -> Claude B.
Controles: analogico | X toque=esquiva, X mantener=sprint | D-pad camara | L lock-on.
Pendiente: culling, combate (player ataca con cuadrado), motor de boss, modelos reales, mundo por chunks, mazmorras, loot, HUD de boss.
