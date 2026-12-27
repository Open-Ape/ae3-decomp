#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

extern const Pair D_00705480;

/* Offers a hit to the inner process; if that ignores it, the monkey will flinch, unless it already acts like a normal
 * monkey. */
s32 monkey_DanceWaitProcess_onHit(void *arg0, s32 arg1, s128 *arg2) {
    s32 key;
    s32 matched;
    s32 result;
    void **object;

    object = M2C_FIELD(arg0, void ***, 0x10);
    if (object != NULL) {
        result = M2C_FIELD(*object, s32 (**)(void **), 8)(object);
    } else {
        result = 0;
    }
    key = M2C_FIELD(arg0, s32 *, 8);
    matched = 0;
    if (key == D_00705480.a) {
        if ((M2C_FIELD(arg0, s32 *, 0xC) == D_00705480.b) || (key == 0)) {
            matched = 1;
        }
    }
    if (((matched & 0xFF) == 0) && (M2C_FIELD(arg0, _Bool *, 0x38) == 0) && (result == 0)) {
        s128 value = *arg2;
        M2C_FIELD(arg0, _Bool *, 0x38) = 1;
        result = 1;
        M2C_FIELD(arg0, s128 *, 0x40) = value;
    }
    return result;
}
