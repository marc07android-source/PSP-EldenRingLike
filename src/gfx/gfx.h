#pragma once
#include "common/types.h"
/* Vertice final del juego: textura, color, posicion (orden exigido por la GE). */
typedef struct { float u, v; u32 color; float x, y, z; } Vtx;
#define GFX_VTX_FMT (GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF)
typedef struct { Vtx *v; u16 *i; u32 nv, ni; } Mesh;

enum { TEX_CLUT8 = 0, TEX_5650 = 1, TEX_8888 = 2 };
/* w,h potencia de 2 (<=512); clut solo para CLUT8 (256 entradas ABGR) */
typedef struct { void *pix; u32 *clut; u16 w, h, stride; u8 fmt, swizzled; } Tex;

int  gfx_init(void);
void gfx_set_fps(int fps);                 /* 30 o 60 */
void gfx_begin(void);
void gfx_camera(Vec3 eye, Vec3 at);
void gfx_draw_mesh(const Mesh *m, const Mat4 *model);
void gfx_tex_bind(const Tex *t);           /* NULL = sin textura */
void gfx_fog(float near, float far, u32 col);
void gfx_fog_enable(int on);               /* llamar dentro del frame (tras gfx_begin) */
void gfx_hud_rect(int x, int y, int w, int h, u32 col);
void gfx_hud_text(int x, int y, u32 col, const char *s); /* 8x8 px, con sombra, max 48 chars */
void gfx_end(void);
