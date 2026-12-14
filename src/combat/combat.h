#pragma once
#include "common/types.h"
/* Capsula vertical: pos = pies, r = radio, h = altura total. */
typedef struct { Vec3 pos; float r, h; } Hurtbox;
/* Capsula a-b con radio r en mundo. owner = id del atacante (0=jugador, >0 enemigos/bosses). */
typedef struct { Vec3 a, b; float r; int dmg; float poise; int owner; } Hitbox;
typedef struct {
    float hp, hp_max, poise, poise_max, poise_idle_t, stagger_t;
    int staggered, invuln, dead;
} Stats;
typedef enum { HIT_MISS = 0, HIT_DAMAGE, HIT_STAGGER, HIT_KILL, HIT_IFRAME } HitResult;

void stats_init(Stats *s, float hp, float poise);
void stats_update(Stats *s);                 /* 1 vez por frame (DT): regenera poise, avanza stagger */
int  combat_overlap(const Hitbox *hb, const Hurtbox *hu);                 /* 1 si se tocan */
HitResult combat_resolve(Stats *target, const Hitbox *hb, const Hurtbox *hu); /* aplica dmg/poise */
