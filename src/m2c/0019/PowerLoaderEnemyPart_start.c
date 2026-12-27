#include "common.h"

typedef struct {
    u8 pad[0x24];
    f32 speed;
} Info;

typedef struct {
    u8 pad[0x28];
    Info *info;
    u8 pad2C[0x6F4 - 0x2C];
    f32 speed;
    u8 pad6F8[6];
    u8 flag;
} Actor;

typedef struct {
    u8 pad[4];
    Actor *actor;
} Obj;

s32 zak_pow_Machine_dispatch(Actor *, s32);

/* At startup, copies life from the profile if present and requests Appearance or Dormant according to the appearance
 * flag. */
void PowerLoaderEnemyPart_start(Obj *self) {
    Actor *a = self->actor;
    if (a->info != 0)
        a->speed = a->info->speed;
    if (a->flag)
        zak_pow_Machine_dispatch(a, 1);
    else
        zak_pow_Machine_dispatch(a, 4);
}
