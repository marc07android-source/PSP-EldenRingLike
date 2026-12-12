#include <pspkernel.h>
#include <pspgu.h>
#include <pspgum.h>
#include <psppower.h>
#include <pspctrl.h>
#include "common/types.h"
#include "gfx/gfx.h"
#include "input/input.h"

PSP_MODULE_INFO("PSPElden", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU);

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

static Vtx cube_v[8] __attribute__((aligned(16))) = {
    {0, 0, 0xff0000ff, -1, -1, -1}, {0, 0, 0xff00ff00,  1, -1, -1},
    {0, 0, 0xffff0000,  1,  1, -1}, {0, 0, 0xff00ffff, -1,  1, -1},
    {0, 0, 0xffff00ff, -1, -1,  1}, {0, 0, 0xffffff00,  1, -1,  1},
    {0, 0, 0xffffffff,  1,  1,  1}, {0, 0, 0xff808080, -1,  1,  1},
};
static u16 cube_i[36] __attribute__((aligned(16))) = {
    0,1,2, 0,2,3,  4,6,5, 4,7,6,  0,3,7, 0,7,4,
    1,5,6, 1,6,2,  0,4,5, 0,5,1,  3,2,6, 3,6,7,
};
static Mesh cube = { cube_v, cube_i, 8, 36 };

int main(void) {
    setup_callbacks();
    scePowerSetClockFrequency(333, 333, 166);
    gfx_init();
    gfx_set_fps(30);
    input_init();
    sceKernelDcacheWritebackAll();

    Pad pad;
    float angle = 0.0f;
    u32 last = sceKernelGetSystemTimeLow();
    float fps = 30.0f;

    while (1) {
        input_poll(&pad);
        angle += 1.0f / 30.0f;
        if (pad.down & PSP_CTRL_CROSS) angle += 0.1f;

        u32 now = sceKernelGetSystemTimeLow();
        u32 dt = now - last;
        last = now;
        if (dt > 0) fps = 0.9f * fps + 0.1f * (1000000.0f / (float)dt);

        gfx_begin();
        Vec3 eye = { 3.0f, 2.5f, 5.0f }, at = { 0.0f, 0.0f, 0.0f };
        gfx_camera(eye, at);
        ScePspFMatrix4 m;
        ScePspFVector3 rot = { angle * 0.5f, angle, 0.0f };
        gumLoadIdentity(&m);
        gumRotateXYZ(&m, &rot);
        gfx_draw_mesh(&cube, (const Mat4 *)&m);
        gfx_hud_rect(10, 10, (int)(fps * 8.0f), 8, fps >= 29.0f ? 0xff00c800 : 0xff0000c8);
        gfx_end();
    }
    return 0;
}
