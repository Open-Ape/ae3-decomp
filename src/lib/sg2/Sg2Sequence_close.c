#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Mod_requestDelete();
s32 Sg2Sequence_stopAtOnce();
extern s32 D_0074E440;

s32 Sg2Sequence_close(s32 arg0) {
    void *var_s0;

    if (arg0 >= 0) {
        var_s0 = (u8 *)&D_0074E440 + (arg0 << 7);
        if (M2C_FIELD(var_s0, s32 *, 0) != 0) {
            Sg2Sequence_stopAtOnce(arg0);
        }
        Sg2Mod_requestDelete(M2C_FIELD(var_s0, s32 *, 8));
        M2C_FIELD(var_s0, s32 *, 0) = 0;
    }
    return 0;
}
