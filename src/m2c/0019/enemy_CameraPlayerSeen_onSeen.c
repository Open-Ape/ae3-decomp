#include "common.h"

typedef struct { u8 pad[0x494]; u8 a494[0x2D4]; s32 h768; u8 pad2[4]; u8 a770[0x88]; f32 f7F8; } X;
typedef struct { u8 pad[4]; X *x; } S;
void EntityHandle_assign(void *, s32);
void enemy_ActionMachine_dispatch(void *, s32);
void zak_kiz_Machine_dispatch(X *, s32);

/* Targets the player with a 10-unit vertical aiming offset, cancels movement and requests Encounter when the player is
 * seen. */
void enemy_CameraPlayerSeen_onSeen(S *p) {
    X *x;
    EntityHandle_assign(p->x->a770, p->x->h768);
    x = p->x;
    x->f7F8 = 10.0f;
    enemy_ActionMachine_dispatch(x->a494, 1);
    zak_kiz_Machine_dispatch(p->x, 3);
}
