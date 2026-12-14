#include <pspkernel.h>
#include <pspgu.h>
#include <pspgum.h>
#include <psppower.h>
#include <pspctrl.h>
#include <math.h>
#include <stdio.h>
#include "common/types.h"
#include "gfx/gfx.h"
#include "input/input.h"
#include "world/world.h"
#include "player/player.h"
#include "camera/camera.h"

PSP_MODULE_INFO("PSPElden", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-1024);

static int exit_cb(int a, int b, void *c) { sceKernelExitGame(); return 0; }
static int cb_thread(SceSize args, void *argp) {
    int id = sceKernelCreateCallback("exit", exit_cb, NULL);
    sceKernelRegisterExitCallback(id);
    sceKernelSleepThreadCB();
    return 0;
}
static void setup_callbacks(void) {
    int t = sceKernelCreateThread("cb", cb_thread, 0x11, 0xFA0, 0, NULL);
    if (t >= 0) sceKernelStartThread(t, 0, NULL);
}

static const u16 BOX_I[36] = {
    0,1,2, 0,2,3,  4,6,5, 4,7,6,  0,3,7, 0,7,4,
    1,5,6, 1,6,2,  0,4,5, 0,5,1,  3,2,6, 3,6,7,
};
static const float BOX_S[8][3] = {
    {-1,-1,-1},{1,-1,-1},{1,1,-1},{-1,1,-1},{-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1},
};
static Vtx v_pl[8] __attribute__((aligned(16)));
static Vtx v_roll[8] __attribute__((aligned(16)));
static Vtx v_dummy[8] __attribute__((aligned(16)));
static Vtx v_nose[8] __attribute__((aligned(16)));
static u16 i_pl[36] __attribute__((aligned(16)));
static u16 i_roll[36] __attribute__((aligned(16)));
static u16 i_dummy[36] __attribute__((aligned(16)));
static u16 i_nose[36] __attribute__((aligned(16)));
static Mesh m_pl, m_roll, m_dummy, m_nose;

static void make_box(Mesh *m, Vtx *v, u16 *idx, u32 c_bot, u32 c_top) {
    for (int k = 0; k < 8; k++) {
        v[k].u = 0.0f; v[k].v = 0.0f;
        v[k].color = (BOX_S[k][1] < 0.0f) ? c_bot : c_top;
        v[k].x = BOX_S[k][0]; v[k].y = BOX_S[k][1]; v[k].z = BOX_S[k][2];
    }
    for (int k = 0; k < 36; k++) idx[k] = BOX_I[k];
    m->v = v; m->i = idx; m->nv = 8; m->ni = 36;
}

static void draw_box(const Mesh *m, Vec3 p, float yaw, Vec3 s) {
    ScePspFMatrix4 mt;
    ScePspFVector3 t = { p.x, p.y, p.z }, sc = { s.x, s.y, s.z };
    gumLoadIdentity(&mt);
    gumTranslate(&mt, &t);
    gumRotateY(&mt, -yaw);
    gumScale(&mt, &sc);
    gfx_draw_mesh(m, (const Mat4 *)&mt);
}

static void bar(int x, int y, int w, int h, float frac, u32 col) {
    if (frac < 0.0f) frac = 0.0f;
    if (frac > 1.0f) frac = 1.0f;
    gfx_hud_rect(x - 1, y - 1, w + 2, h + 2, 0xff000000);
    gfx_hud_rect(x, y, (int)(w * frac), h, col);
}

int main(void) {
    setup_callbacks();
    scePowerSetClockFrequency(333, 333, 166);
    gfx_init();
    gfx_set_fps(30);
    gfx_fog(25.0f, 70.0f, 0xff402818);
    input_init();
    world_init();

    make_box(&m_pl,    v_pl,    i_pl,    0xff806040, 0xffc0a080);
    make_box(&m_roll,  v_roll,  i_roll,  0xffd0d060, 0xffffffa0);
    make_box(&m_dummy, v_dummy, i_dummy, 0xff202080, 0xff4040e0);
    make_box(&m_nose,  v_nose,  i_nose,  0xff00c0ff, 0xff00ffff);
    sceKernelDcacheWritebackAll();

    Player pl; player_init(&pl);
    Camera cam; camera_init(&cam);
    Pad pad;
    Vec3 dummy = { 8.0f, 0.0f, -10.0f };
    int locked = 0;
    int dbg_fog = 1, dbg_tex = 1, dbg_ground = 1;
    u32 last = sceKernelGetSystemTimeLow();
    float fps = 30.0f;

    while (1) {
        input_poll(&pad);
        if (pad.pressed & PSP_CTRL_SELECT) dbg_fog = !dbg_fog;
        if (pad.pressed & PSP_CTRL_START) dbg_tex = !dbg_tex;
        if (pad.pressed & PSP_CTRL_RTRIGGER) dbg_ground = !dbg_ground;
        world_set_flags(dbg_tex, dbg_ground);

        float dx = dummy.x - pl.pos.x, dz = dummy.z - pl.pos.z;
        float d2 = dx * dx + dz * dz;
        if (pad.pressed & PSP_CTRL_LTRIGGER) {
            if (locked) locked = 0;
            else if (d2 < 25.0f * 25.0f) locked = 1;
        }
        if (locked && d2 > 35.0f * 35.0f) locked = 0;

        camera_update(&cam, &pad, &pl.pos, locked, &dummy);
        player_update(&pl, &pad, cam.yaw, locked, &dummy);
        world_update(pl.pos);

        u32 now = sceKernelGetSystemTimeLow();
        u32 dt = now - last;
        last = now;
        if (dt > 0) fps = 0.9f * fps + 0.1f * (1000000.0f / (float)dt);

        gfx_begin();
        gfx_fog_enable(dbg_fog);
        gfx_camera(cam.eye, cam.at);
        world_draw();

        Vec3 dp = { dummy.x, 1.2f, dummy.z }, ds = { 0.6f, 1.2f, 0.6f };
        draw_box(&m_dummy, dp, 0.0f, ds);

        Vec3 pp = { pl.pos.x, pl.pos.y + 0.9f, pl.pos.z }, ps = { 0.35f, 0.9f, 0.35f };
        draw_box(pl.invuln ? &m_roll : &m_pl, pp, pl.yaw, ps);
        Vec3 np = { pl.pos.x + sinf(pl.yaw) * 0.4f, pl.pos.y + 1.5f, pl.pos.z - cosf(pl.yaw) * 0.4f };
        Vec3 ns = { 0.12f, 0.12f, 0.2f };
        draw_box(&m_nose, np, pl.yaw, ns);

        bar(10, 10, 120, 8, pl.hp / pl.hp_max, 0xff2020d0);
        bar(10, 22, 90, 6, pl.stam / pl.stam_max, 0xff30c030);
        if (locked) gfx_hud_text(436, 10, 0xff00ffff, "LOCK");
        char buf[16];
        snprintf(buf, sizeof(buf), "%d FPS", (int)(fps + 0.5f));
        gfx_hud_text(10, 256, fps >= 29.0f ? 0xff80ff80 : 0xff8080ff, buf);
        gfx_hud_text(10, 40, 0xffffffff, "X:ROLL  L:LOCK");
        char d[48];
        snprintf(d, sizeof(d), "FOG%d TEX%d GND%d TEXOK%d", dbg_fog, dbg_tex, dbg_ground, world_tex_ok());
        gfx_hud_text(10, 52, 0xff00ffff, d);
        snprintf(d, sizeof(d), "EYE %d %d %d", (int)(cam.eye.x * 10), (int)(cam.eye.y * 10), (int)(cam.eye.z * 10));
        gfx_hud_text(10, 62, 0xff00ffff, d);
        snprintf(d, sizeof(d), "PL %d %d  MEM %dKB", (int)(pl.pos.x * 10), (int)(pl.pos.z * 10), (int)(sceKernelMaxFreeMemSize() / 1024));
        gfx_hud_text(10, 72, 0xff00ffff, d);
        gfx_end();
    }
    return 0;
}
