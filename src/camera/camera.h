#pragma once
#include "common/types.h"
#include "input/input.h"
typedef struct { float yaw, pitch, dist; Vec3 eye, at; } Camera;
void camera_init(Camera *c);
void camera_update(Camera *c, const Pad *pad, const Vec3 *player_pos, int locked, const Vec3 *target);
