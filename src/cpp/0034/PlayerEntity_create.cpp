#include "game/entity/PlayerEntity.h"

struct Config {
    s32 f0;
    u8 pad4[8];
    s32 fC;
};

extern "C" {
extern Config D_00649910;
void PlayerEntity_construct(PlayerEntity *, s32, s32, s32, u128, u128);
}

extern "C" PlayerEntity *PlayerEntity_create(s32 id, u128 a, u128 b)
{
    /* matching device: register pin plus an empty asm that uses it; retail keeps id in s2 and the new object in s3 */
    register s32 keep __asm__("$18") = id;
    PlayerEntity *o = (PlayerEntity *)operator new(sizeof(PlayerEntity));
    __asm__("" : "+r"(keep));
    PlayerEntity_construct(o, keep, D_00649910.f0, D_00649910.fC, a, b);
    return o;
}
