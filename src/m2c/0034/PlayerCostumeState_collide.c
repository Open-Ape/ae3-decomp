#include "common.h"
#include "m2c_macros.h"

s32 PlayerCostumeState_collideBody();
M2C_UNK PlayerState_changeTo(s32, s32);

s32 PlayerCostumeState_collide(s32 arg0) {
    return PlayerState_changeTo(arg0, PlayerCostumeState_collideBody(arg0));
}
