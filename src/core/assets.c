#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <pspkernel.h>
#include "core/assets.h"

static u32 hash32(u32 x) {
    x ^= x >> 16; x *= 0x7feb352dU; x ^= x >> 15; x *= 0x846ca68bU; x ^= x >> 16;
    return x;
}

int tex_make_grass(Tex *t) {
    const int w = 64, h = 64;
    u32 *p = (u32 *)memalign(16, w * h * 4);
    if (!p) return -1;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            u32 n = hash32((u32)x * 73856093u ^ (u32)y * 19349663u) & 255;
            int g = 120 + (int)(n >> 2) + (((x >> 3) ^ (y >> 3)) & 1) * 10;
            int r = g * 55 / 100, b = g * 30 / 100;
            p[y * w + x] = 0xff000000u | ((u32)b << 16) | ((u32)g << 8) | (u32)r;
        }
    }
    t->pix = p; t->clut = NULL; t->w = w; t->h = h; t->stride = w;
    t->fmt = TEX_8888; t->swizzled = 0;
    sceKernelDcacheWritebackAll();
    return 0;
}

int pmesh_load(Mesh *m, const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    u32 hd[4];
    if (fread(hd, 4, 4, f) != 4 || memcmp(hd, "PMSH", 4) != 0) { fclose(f); return -2; }
    u32 nv = hd[1], ni = hd[2];
    m->v = (Vtx *)memalign(16, nv * sizeof(Vtx));
    m->i = (u16 *)memalign(16, ni * sizeof(u16));
    if (!m->v || !m->i) { fclose(f); return -3; }
    u32 pad = (16 - (nv * sizeof(Vtx)) % 16) % 16;
    int ok = fread(m->v, sizeof(Vtx), nv, f) == nv;
    if (ok && pad) fseek(f, (long)pad, SEEK_CUR);
    ok = ok && fread(m->i, 2, ni, f) == ni;
    fclose(f);
    if (!ok) return -4;
    m->nv = nv; m->ni = ni;
    sceKernelDcacheWritebackAll();
    return 0;
}

int ptex_load(Tex *t, const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    unsigned char hd[16];
    if (fread(hd, 1, 16, f) != 16 || memcmp(hd, "PTEX", 4) != 0) { fclose(f); return -2; }
    u16 w = hd[4] | (hd[5] << 8), h = hd[6] | (hd[7] << 8), stride = hd[12] | (hd[13] << 8);
    if (hd[8] != TEX_CLUT8) { fclose(f); return -3; }
    u32 size = (u32)stride * ((h + 7) & ~7u);
    t->clut = (u32 *)memalign(16, 1024);
    t->pix = memalign(16, size);
    if (!t->clut || !t->pix) { fclose(f); return -4; }
    int ok = fread(t->clut, 4, 256, f) == 256 && fread(t->pix, 1, size, f) == size;
    fclose(f);
    if (!ok) return -5;
    t->w = w; t->h = h; t->stride = stride; t->fmt = TEX_CLUT8; t->swizzled = hd[9];
    sceKernelDcacheWritebackAll();
    return 0;
}
