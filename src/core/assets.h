#pragma once
#include "gfx/gfx.h"
/* Todas devuelven 0 si OK, <0 si error. Solo llamar fuera del bucle de juego. */
int pmesh_load(Mesh *m, const char *path);   /* .pmesh, ruta relativa al EBOOT */
int ptex_load(Tex *t, const char *path);     /* .ptex CLUT8 swizzled */
int tex_make_grass(Tex *t);                  /* textura procedural 64x64 8888 (pruebas) */
