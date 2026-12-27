#include "common.h"
#include "m2c_macros.h"

struct Name;

/* Halts the pictures of a stream that plays by making it ready again; the sound is not touched, and nothing uses this. */
s32 IpicStream_halt(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) == 4) {
        var_v0 = 1;
        M2C_FIELD(arg0, s32 *, 8) = 3;
    }
    return var_v0;
}
