#pragma once
#include "common/types.h"
/* Vertice final del juego: textura, color, posicion (orden exigido por la GE). */
typedef struct { float u, v; u32 color; float x, y, z; } Vtx;
#define GFX_VTX_FMT (GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF)
typedef struct { Vtx *v; u16 *i; u32 nv, ni; } Mesh;

int  gfx_init(void);
void gfx_set_fps(int fps);                 /* 30 o 60 */
void gfx_begin(void);
void gfx_camera(Vec3 eye, Vec3 at);
void gfx_draw_mesh(const Mesh *m, const Mat4 *model);
void gfx_fog(float near, float far, u32 col);
void gfx_hud_rect(int x, int y, int w, int h, u32 col);
void gfx_end(void);
/* gfx_hud_text: pendiente (Fase 1, fuente bitmap) */
