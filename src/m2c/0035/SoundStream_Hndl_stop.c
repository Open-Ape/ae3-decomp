#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2ExSt_stop();
M2C_UNK Sg2ExSt_close();

/* Stops a stream that is playing; the second value says whether at once or in the next update. */
s32 SoundStream_Hndl_stop(s32 *arg0, s32 arg1) {
    s32 temp_a1;
    s32 var_v0;
    void *var_s0;

    temp_a1 = arg1 & 0xFF;
    var_v0 = 0;
    if (*arg0 != 9) {
        goto block_4;
    }
    if (temp_a1 == 0) {
        goto block_5;
    }
    var_s0 = (u8 *)arg0 + 0x90;
    *arg0 = 0xC;
    Sg2ExSt_stop(var_s0, temp_a1);
    Sg2ExSt_close(var_s0);
block_3:
    var_v0 = 1;
block_4:
    return var_v0;
block_5:
    *arg0 = 0xB;
    goto block_3;
}
