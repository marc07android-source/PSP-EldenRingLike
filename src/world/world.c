#include "world/world.h"
#include "gfx/gfx.h"
#include "core/assets.h"

#define N 40
#define TILE 4.0f
#define HALF (N * TILE * 0.5f)

static Vtx wv[N * N * 4] __attribute__((aligned(16)));
static u16 wi[N * N * 6] __attribute__((aligned(16)));
static Mesh wm = { wv, wi, N * N * 4, N * N * 6 };
static Tex ground_tex;
static int w_tex = 1, w_vis = 1;
static const Mat4 IDENT = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };

void world_init(void) {
    tex_make_grass(&ground_tex);
    int k = 0, q = 0;
    for (int z = 0; z < N; z++) {
        for (int x = 0; x < N; x++) {
            float x0 = -HALF + x * TILE, z0 = -HALF + z * TILE;
            u32 c = ((x + z) & 1) ? 0xffe0e0e0 : 0xffffffff;
            float px[4] = { x0, x0 + TILE, x0 + TILE, x0 };
            float pz[4] = { z0, z0, z0 + TILE, z0 + TILE };
            static const float pu[4] = { 0, 1, 1, 0 }, pv[4] = { 0, 0, 1, 1 };
            for (int j = 0; j < 4; j++) {
                wv[k + j].u = pu[j]; wv[k + j].v = pv[j]; wv[k + j].color = c;
                wv[k + j].x = px[j]; wv[k + j].y = 0; wv[k + j].z = pz[j];
            }
            wi[q++] = k; wi[q++] = k + 1; wi[q++] = k + 2;
            wi[q++] = k; wi[q++] = k + 2; wi[q++] = k + 3;
            k += 4;
        }
    }
}

float world_height(float x, float z) { return 0.0f; }

int world_collide(Vec3 *pos, float radius) {
    int hit = 0;
    float lim = HALF - radius;
    if (pos->x > lim)  { pos->x = lim;  hit = 1; }
    if (pos->x < -lim) { pos->x = -lim; hit = 1; }
    if (pos->z > lim)  { pos->z = lim;  hit = 1; }
    if (pos->z < -lim) { pos->z = -lim; hit = 1; }
    return hit;
}

void world_update(Vec3 center) { (void)center; }

int world_tex_ok(void) { return ground_tex.pix != NULL; }
void world_set_flags(int textured, int visible) { w_tex = textured; w_vis = visible; }

void world_draw(void) {
    if (!w_vis) return;
    gfx_tex_bind((w_tex && ground_tex.pix) ? &ground_tex : NULL);
    gfx_draw_mesh(&wm, &IDENT);
    gfx_tex_bind(NULL);
}
