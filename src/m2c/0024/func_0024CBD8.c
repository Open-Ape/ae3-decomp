#include "common.h"
#include "m2c_macros.h"

struct Name;

/* The later versions have four more states before these. */
#ifdef VERSION_SCPS_15096
enum { STATE_READY = 3, STATE_PLAYING = 5 };
#else
enum { STATE_READY = 7, STATE_PLAYING = 9 };
#endif

s32 func_0024CBD8(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) == STATE_PLAYING) {
        var_v0 = 1;
        M2C_FIELD(arg0, s32 *, 8) = STATE_READY;
    }
    return var_v0;
}
