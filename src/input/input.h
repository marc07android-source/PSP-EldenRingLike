#pragma once
#include "common/types.h"
typedef struct { float lx, ly, rx, ry; u32 down, pressed; } Pad; /* ejes -1..1; rx,ry siempre 0 en PSP-1000 */
void input_init(void);
void input_poll(Pad *p);
