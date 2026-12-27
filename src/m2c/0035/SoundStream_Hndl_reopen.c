#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2ExStAdpcmOpenFake(s32);
M2C_UNK Sg2ExSt_startPreload(s32);

/* Opens the stream once more with the data it has and begins to fill its buffer; nothing calls it. */
s32 SoundStream_Hndl_reopen(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x90;
    Sg2ExStAdpcmOpenFake(temp_s0);
    Sg2ExSt_startPreload(temp_s0);
    return 1;
}
