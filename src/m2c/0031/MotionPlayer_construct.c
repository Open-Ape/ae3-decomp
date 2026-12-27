#include "common.h"
#include "m2c_macros.h"

M2C_UNK MotionPart_construct(s32);
s32 (***playerCamera_findInterface())(M2C_UNK);
void *MotionPlayer_reset(void *arg0);

/* Prepares a player for the motions of one layer of a model with an empty queue of four places. */
void MotionPlayer_construct(void *arg0) {
    s32 var_s2;
    void *var_s0;

    var_s0 = arg0;
    var_s2 = 3;
    do {
        var_s2 -= 1;
        MotionPart_construct(var_s0 + 0x20);
        var_s0 += 0x50;
    } while (var_s2 != -1);
    M2C_FIELD(arg0, s8 *, 0x150) = 0;
    M2C_FIELD(arg0, s8 *, 0x152) = 0;
    M2C_FIELD(arg0, s8 *, 0x153) = 0;
    MotionPlayer_reset(arg0);
}
