#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_0074E440;

/* Returns the state of a music sequence: 0 free, 1 stopped, 2 playing, 3 or 4 paused; nothing calls this. */
s32 Sg2Sequence_getState(s32 arg0) {
    if (arg0 >= 0) {
        return *((arg0 << 5) + &D_0074E440);
    }
    return 1;
}
