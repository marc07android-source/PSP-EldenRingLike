#include <pspctrl.h>
#include "input/input.h"

static u32 prev = 0;

void input_init(void) {
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
}

static float axis(unsigned char v) {
    float f = ((float)v - 128.0f) / 128.0f;
    if (f > -0.15f && f < 0.15f) return 0.0f;
    return f;
}

void input_poll(Pad *p) {
    SceCtrlData d;
    sceCtrlPeekBufferPositive(&d, 1);
    p->lx = axis(d.Lx);
    p->ly = axis(d.Ly);
    p->rx = 0.0f;
    p->ry = 0.0f;
    p->down = d.Buttons;
    p->pressed = d.Buttons & ~prev;
    prev = d.Buttons;
}
