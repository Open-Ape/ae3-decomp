#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Slot_unreserve();
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();
extern s32 D_00746EF0;

/* Gives all voices that were reserved for streams back to the effects and music. */
s32 Sg2ExSt_unreserveVoices(void) {
    s32 *p;
    s32 i;
    s32 n;

    i = 0;
    p = &D_00746EF0;
    n = 0;
    do {
        if (*p++ > 0) {
            n += 1;
            Sg2Slot_unreserve(i);
        }
        i += 1;
    } while (i < 0x30);
    return n;
}
