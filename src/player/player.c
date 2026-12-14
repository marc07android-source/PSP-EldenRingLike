#include <math.h>
#include <string.h>
#include <pspctrl.h>
#include "player/player.h"
#include "world/world.h"

#define RUN_SPEED 5.0f
#define SPRINT_SPEED 7.5f
#define ROLL_TIME 0.6f
#define ROLL_IFRAMES 0.35f
#define ROLL_COST 15.0f
#define TAP_TIME 0.25f

static float wrap(float a) {
    while (a > PI_F) a -= 2.0f * PI_F;
    while (a < -PI_F) a += 2.0f * PI_F;
    return a;
}
static float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }

void player_init(Player *p) {
    memset(p, 0, sizeof(*p));
    p->hp = p->hp_max = 100.0f;
    p->stam = p->stam_max = 100.0f;
}

void player_update(Player *p, const Pad *pad, float cam_yaw, int locked, const Vec3 *target) {
    float mx = pad->lx, mz = -pad->ly;
    float mag = sqrtf(mx * mx + mz * mz);
    if (mag > 1.0f) { mx /= mag; mz /= mag; mag = 1.0f; }
    float sy = sinf(cam_yaw), cy = cosf(cam_yaw);
    Vec3 wish = { cy * mx + sy * mz, 0.0f, sy * mx - cy * mz };

    int cross = (pad->down & PSP_CTRL_CROSS) != 0;
    int tap = 0;
    if (cross) p->cross_t += DT;
    else { tap = (p->cross_t > 0.0f && p->cross_t <= TAP_TIME); p->cross_t = 0.0f; }
    p->sprinting = 0;

    if (p->rolling) {
        p->roll_t += DT;
        float v = 8.0f * (1.0f - 0.7f * p->roll_t / ROLL_TIME);
        p->pos.x += p->roll_dir.x * v * DT;
        p->pos.z += p->roll_dir.z * v * DT;
        p->invuln = p->roll_t < ROLL_IFRAMES;
        if (p->roll_t >= ROLL_TIME) { p->rolling = 0; p->invuln = 0; }
    } else if (tap && p->stam > 0.0f) {
        if (mag > 0.1f) { p->roll_dir.x = wish.x / mag; p->roll_dir.z = wish.z / mag; }
        else { p->roll_dir.x = -sinf(p->yaw); p->roll_dir.z = cosf(p->yaw); }
        p->yaw = atan2f(p->roll_dir.x, -p->roll_dir.z);
        p->rolling = 1; p->roll_t = 0.0f;
        p->stam -= ROLL_COST; p->stam_delay = 0.8f;
    } else {
        float speed = RUN_SPEED;
        if (cross && p->cross_t > TAP_TIME && mag > 0.1f && p->stam > 0.0f) {
            p->sprinting = 1; speed = SPRINT_SPEED;
            p->stam -= 10.0f * DT; p->stam_delay = 0.5f;
        }
        if (mag > 0.1f) { p->pos.x += wish.x * speed * DT; p->pos.z += wish.z * speed * DT; }
        if (locked && target) {
            float want = atan2f(target->x - p->pos.x, -(target->z - p->pos.z));
            p->yaw += wrap(want - p->yaw) * 0.3f;
        } else if (mag > 0.1f) {
            float want = atan2f(wish.x, -wish.z);
            p->yaw += clampf(wrap(want - p->yaw), -12.0f * DT, 12.0f * DT);
        }
    }

    if (!p->rolling && !p->sprinting) {
        if (p->stam_delay > 0.0f) p->stam_delay -= DT;
        else p->stam += 30.0f * DT;
    }
    p->stam = clampf(p->stam, 0.0f, p->stam_max);
    world_collide(&p->pos, 0.4f);
    p->pos.y = world_height(p->pos.x, p->pos.z);
}
