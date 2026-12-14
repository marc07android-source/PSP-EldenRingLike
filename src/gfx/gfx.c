#include <string.h>
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>
#include "gfx/gfx.h"
#include "gfx/font8x8.h"

#define BUF_W 512
#define SCR_W 480
#define SCR_H 272

static unsigned int __attribute__((aligned(16))) list[262144];
static int vblanks = 2;
static int fog_on = 0;
typedef struct { u32 c; short x, y, z; } V2;

static void v2(V2 *p, int x, int y, u32 c) { p->c = c; p->x = x; p->y = y; p->z = 0; }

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
    sceGuDisable(GU_CULL_FACE); /* TODO: activar con GU_CCW cuando haya modelos reales */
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

void gfx_tex_bind(const Tex *t) {
    if (!t) { sceGuDisable(GU_TEXTURE_2D); return; }
    sceGuEnable(GU_TEXTURE_2D);
    if (t->fmt == TEX_CLUT8) {
        sceGuClutMode(GU_PSM_8888, 0, 0xff, 0);
        sceGuClutLoad(32, t->clut);
        sceGuTexMode(GU_PSM_T8, 0, 0, t->swizzled);
    } else if (t->fmt == TEX_5650) {
        sceGuTexMode(GU_PSM_5650, 0, 0, t->swizzled);
    } else {
        sceGuTexMode(GU_PSM_8888, 0, 0, t->swizzled);
    }
    sceGuTexImage(0, t->w, t->h, t->stride, t->pix);
    sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexWrap(GU_REPEAT, GU_REPEAT);
}

void gfx_fog(float near, float far, u32 col) {
    sceGuFog(near, far, col);
    sceGuEnable(GU_FOG);
    fog_on = 1;
}

void gfx_fog_enable(int on) {
    fog_on = on;
    if (on) sceGuEnable(GU_FOG); else sceGuDisable(GU_FOG);
}

static void hud_begin(void) {
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDisable(GU_TEXTURE_2D);
    if (fog_on) sceGuDisable(GU_FOG);
}
static void hud_end(void) {
    if (fog_on) sceGuEnable(GU_FOG);
    sceGuEnable(GU_DEPTH_TEST);
}

void gfx_hud_rect(int x, int y, int w, int h, u32 col) {
    V2 *v = (V2 *)sceGuGetMemory(2 * sizeof(V2));
    v2(&v[0], x, y, col);
    v2(&v[1], x + w, y + h, col);
    hud_begin();
    sceGuDrawArray(GU_SPRITES, GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 2, 0, v);
    hud_end();
}

static void text_pass(int x, int y, u32 col, const char *s, int len) {
    V2 *v = (V2 *)sceGuGetMemory(len * 64 * sizeof(V2));
    int n = 0;
    for (int c = 0; c < len; c++) {
        unsigned ch = (unsigned char)s[c];
        if (ch > 127) ch = '?';
        for (int row = 0; row < 8; row++) {
            unsigned bits = font8x8[ch][row];
            int b = 0;
            while (b < 8) {
                if (bits & (1u << b)) {
                    int e = b;
                    while (e < 8 && (bits & (1u << e))) e++;
                    v2(&v[n], x + c * 8 + b, y + row, col);
                    v2(&v[n + 1], x + c * 8 + e, y + row + 1, col);
                    n += 2;
                    b = e;
                } else b++;
            }
        }
    }
    if (n > 0) {
        hud_begin();
        sceGuDrawArray(GU_SPRITES, GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, n, 0, v);
        hud_end();
    }
}

void gfx_hud_text(int x, int y, u32 col, const char *s) {
    int len = (int)strlen(s);
    if (len > 48) len = 48;
    if (len <= 0) return;
    text_pass(x + 1, y + 1, 0xff000000, s, len);
    text_pass(x, y, col, s, len);
}

void gfx_end(void) {
    sceGuFinish();
    sceGuSync(0, 0);
    for (int i = 0; i < vblanks; i++) sceDisplayWaitVblankStart();
    sceGuSwapBuffers();
}
