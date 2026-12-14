#pragma once
#include "common/types.h"
void  world_init(void);
float world_height(float x, float z);
int   world_collide(Vec3 *pos, float radius);
void  world_update(Vec3 center);
void  world_draw(void);
