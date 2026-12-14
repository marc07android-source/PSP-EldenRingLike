#pragma once
#include "common/types.h"
#include "combat/combat.h"
/* Espacio local del dueno: x = derecha, y = arriba, z = DELANTE. Mundo: f=(sin yaw,0,-cos yaw), derecha=(cos yaw,0,sin yaw). */
typedef struct {
    const char *name;
    u8 windup, active, recover;      /* frames a 30fps */
    Vec3 off_a, off_b; float r;      /* capsula del golpe, local */
    int dmg; float poise;
    float lunge;                     /* m/s hacia delante durante windup+active */
    float stam;                      /* coste de stamina */
    u8 cancel;                       /* frame desde el cual se puede cancelar con esquiva (0 = nunca) */
} AttackDef;
typedef struct { const AttackDef *def; int frame, running, hit_done; } AttackState;

void attack_start(AttackState *a, const AttackDef *d);
/* Avanza 1 frame. Mueve *pos por lunge. Devuelve 1 y rellena *out si el hitbox esta activo y aun no golpeo. */
int  attack_update(AttackState *a, Vec3 *pos, float yaw, int owner_id, Hitbox *out);
void attack_mark_hit(AttackState *a);        /* un golpe impacta una sola vez por swing */
int  attack_busy(const AttackState *a);      /* 1 mientras windup/active/recover */
int  attack_can_cancel(const AttackState *a);
