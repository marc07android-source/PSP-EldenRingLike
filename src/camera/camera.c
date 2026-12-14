#include <math.h>
#include <pspctrl.h>
#include "camera/camera.h"
#include "world/world.h"

static float wrap(float a) {
    while (a > PI_F) a -= 2.0f * PI_F;
    while (a < -PI_F) a += 2.0f * PI_F;
    return a;
}

void camera_init(Camera *c) {
    c->yaw = 0.0f; c->pitch = 0.35f; c->dist = 5.0f;
    c->eye = (Vec3){ 0, 3, 5 }; c->at = (Vec3){ 0, 1.5f, 0 };
}

void camera_update(Camera *c, const Pad *pad, const Vec3 *pp, int locked, const Vec3 *tp) {
    if (locked && tp) {
        float want = atan2f(tp->x - pp->x, -(tp->z - pp->z));
        c->yaw += wrap(want - c->yaw) * 0.15f;
        c->pitch += (0.30f - c->pitch) * 0.1f;
    } else {
        if (pad->down & PSP_CTRL_LEFT)  c->yaw -= 2.0f * DT;
        if (pad->down & PSP_CTRL_RIGHT) c->yaw += 2.0f * DT;
        if (pad->down & PSP_CTRL_UP)    c->pitch -= 1.2f * DT;
        if (pad->down & PSP_CTRL_DOWN)  c->pitch += 1.2f * DT;
        if (c->pitch < -0.2f) c->pitch = -0.2f;
        if (c->pitch > 1.2f)  c->pitch = 1.2f;
    }
    Vec3 want_at = { pp->x, pp->y + 1.5f, pp->z };
    c->at.x += (want_at.x - c->at.x) * 0.3f;
    c->at.y += (want_at.y - c->at.y) * 0.3f;
    c->at.z += (want_at.z - c->at.z) * 0.3f;
    float cp = cosf(c->pitch);
    c->eye.x = c->at.x - cp * sinf(c->yaw) * c->dist;
    c->eye.y = c->at.y + sinf(c->pitch) * c->dist;
    c->eye.z = c->at.z + cp * cosf(c->yaw) * c->dist;
    float minh = world_height(c->eye.x, c->eye.z) + 0.3f;
    if (c->eye.y < minh) c->eye.y = minh;
}
