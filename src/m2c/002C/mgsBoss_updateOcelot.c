#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK MGSBossCamera_approach(s32, QuadwordPair);
M2C_UNK MGSBossCamera_followNear(s32, M2C_UNK);
extern QuadwordPair D_006F9AE0;

/* Moves the near camera of the last fight after the player in every frame. */
s32 mgsBoss_updateOcelot(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    MGSBossCamera_followNear(arg1, 0);
    MGSBossCamera_approach(arg1, COPY_QUADWORD_PAIR(D_006F9AE0));
    return arg3;
}
