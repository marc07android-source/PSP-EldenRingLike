#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>
#include "gfx/gfx.h"

#define BUF_W 512
#define SCR_W 480
#define SCR_H 272

static unsigned int __attribute__((aligned(16))) list[262144];
static int vblanks = 2;
typedef struct { u32 c; short x, y, z; } V2;

int gfx_init(void) {
    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, (void *)0, BUF_W);
    sceGuDispBuffer(SCR_W, SCR_H, (void *)0x88000, BUF_W);
    sceGuDepthBuffer((void *)0x110000, BUF_W);
    sceGuOffset(2048 - (SCR_W / 2), 2048 - (SCR_H / 2));
    sceGuViewport(2048, 2048, SCR_W, SCR_H);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCR_W, SCR_H);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDepthFunc(GU_GEQUAL);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuDisable(GU_CULL_FACE); /* TODO Fase 1: activar y verificar winding */
    sceGuShadeModel(GU_SMOOTH);
    sceGuDisable(GU_TEXTURE_2D);
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);
    return 0;
}

void gfx_set_fps(int fps) { vblanks = (fps >= 60) ? 1 : 2; }

void gfx_begin(void) {
    sceGuStart(GU_DIRECT, list);
    sceGuClearColor(0xff402818);
    sceGuClearDepth(0);
    sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
    sceGumMatrixMode(GU_PROJECTION);
    sceGumLoadIdentity();
    sceGumPerspective(60.0f, (float)SCR_W / SCR_H, 0.5f, 200.0f);
    sceGumMatrixMode(GU_MODEL);
    sceGumLoadIdentity();
}

void gfx_camera(Vec3 eye, Vec3 at) {
    ScePspFMatrix4 m;
    ScePspFVector3 e = { eye.x, eye.y, eye.z };
    ScePspFVector3 a = { at.x, at.y, at.z };
    ScePspFVector3 up = { 0.0f, 1.0f, 0.0f };
    gumLoadIdentity(&m);
    gumLookAt(&m, &e, &a, &up);
    sceGumMatrixMode(GU_VIEW);
    sceGumLoadMatrix(&m);
    sceGumMatrixMode(GU_MODEL);
}

void gfx_draw_mesh(const Mesh *mesh, const Mat4 *model) {
    sceGumMatrixMode(GU_MODEL);
    sceGumLoadMatrix((const ScePspFMatrix4 *)model);
    sceGumDrawArray(GU_TRIANGLES, GFX_VTX_FMT | GU_INDEX_16BIT | GU_TRANSFORM_3D,
                    mesh->ni, mesh->i, mesh->v);
}

void gfx_fog(float near, float far, u32 col) {
    sceGuFog(near, far, col);
    sceGuEnable(GU_FOG);
}

void gfx_hud_rect(int x, int y, int w, int h, u32 col) {
    V2 *v = (V2 *)sceGuGetMemory(2 * sizeof(V2));
    v[0].c = col; v[0].x = x;     v[0].y = y;     v[0].z = 0;
    v[1].c = col; v[1].x = x + w; v[1].y = y + h; v[1].z = 0;
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDisable(GU_TEXTURE_2D);
    sceGuDrawArray(GU_SPRITES, GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 2, 0, v);
    sceGuEnable(GU_DEPTH_TEST);
}

void gfx_end(void) {
    sceGuFinish();
    sceGuSync(0, 0);
    for (int i = 0; i < vblanks; i++) sceDisplayWaitVblankStart();
    sceGuSwapBuffers();
}
