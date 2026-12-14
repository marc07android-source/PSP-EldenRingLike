#pragma once
#include "common/types.h"
#include "input/input.h"
typedef struct {
    Vec3 pos; float yaw;                 /* forward = (sin yaw, 0, -cos yaw) */
    float hp, hp_max, stam, stam_max;
    float stam_delay, cross_t, roll_t;
    Vec3 roll_dir;
    int rolling, sprinting, invuln;
} Player;
void player_init(Player *p);
void player_update(Player *p, const Pad *pad, float cam_yaw, int locked, const Vec3 *target);
