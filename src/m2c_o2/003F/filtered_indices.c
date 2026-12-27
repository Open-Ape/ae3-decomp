#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_fromIndex(s32);
extern M2C_UNK D_0074B700;

/* Collects the active voices of a sound bank and channel that play a certain tone; nothing calls this. */
s32 Sg2Slot_listOfBankTone(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_UNK *var_s0;
    s32 *var_s4;
    s32 var_s1;
    s32 var_s6;

    var_s0 = &D_0074B700;
    var_s1 = 0;
    var_s4 = arg0;
    var_s6 = 0;
    do {
        if ((M2C_FIELD(var_s0, s32 *, 0) & 1) && (M2C_FIELD(var_s0, s32 *, 0x10) == arg1) && (M2C_FIELD(var_s0, s32 *, 0x14) == arg2) && (M2C_FIELD(var_s0, s32 *, 0x68) == arg3) && (M2C_FIELD(var_s0, s32 *, 0x28) == arg4)) {
            var_s6 += 1;
            *var_s4 = Sg2SlotHandle_fromIndex(var_s1);
            var_s4 += 1;
        }
        var_s1 += 1;
        var_s0 += 58;
    } while (var_s1 < 0x30);
    return var_s6;
}

/* Collects the active voices of a player's channel that already play a certain tone, to let them glide to a new note. */
s32 Sg2Slot_listOfOwnerTone(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_UNK *var_s0;
    s32 *var_s4;
    s32 var_s1;
    s32 var_s6;

    var_s0 = &D_0074B700;
    var_s1 = 0;
    var_s4 = arg0;
    var_s6 = 0;
    do {
        if ((M2C_FIELD(var_s0, s32 *, 0) & 1) && (M2C_FIELD(var_s0, s32 *, 0xC) == arg1) && (M2C_FIELD(var_s0, s32 *, 0x14) == arg2) && (M2C_FIELD(var_s0, s32 *, 0x68) == arg3) && (M2C_FIELD(var_s0, s32 *, 0x28) == arg4)) {
            var_s6 += 1;
            *var_s4 = Sg2SlotHandle_fromIndex(var_s1);
            var_s4 += 1;
        }
        var_s1 += 1;
        var_s0 += 58;
    } while (var_s1 < 0x30);
    return var_s6;
}
