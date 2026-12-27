#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK Sg2ExStAdpcmPlay(s32);

/* Starts a stream that is loaded; returns 1 if it was ready and 0 otherwise. */
s32 IpicStream_play(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) == 3) {
        if (M2C_FIELD(arg0, u8 *, 0x60) != 0) {
            Sg2ExStAdpcmPlay(M2C_FIELD(arg0, s32 *, 0x24));
        }
        var_v0 = 1;
        M2C_FIELD(arg0, s32 *, 8) = 4;
    }
    return var_v0;
}
