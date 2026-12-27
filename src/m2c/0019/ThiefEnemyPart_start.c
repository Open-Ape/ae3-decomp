#include "common.h"

typedef struct {
    u8 pad[0x10];
    u8 sub[0x73C];
    u8 done;
} Actor;

typedef struct {
    u8 pad[4];
    Actor *actor;
} Obj;

void enemy_Thief_enterMesh(void *);
s32 zak_dro_Machine_dispatch(Actor *, s32);

/* Requests appearance if configured, otherwise attempts to start navigation and requests idle. */
void ThiefEnemyPart_start(Obj *self) {
    Actor *a = self->actor;
    if (a->done) {
        zak_dro_Machine_dispatch(a, 1);
    } else {
        enemy_Thief_enterMesh(a->sub);
        zak_dro_Machine_dispatch(self->actor, 10);
    }
}
