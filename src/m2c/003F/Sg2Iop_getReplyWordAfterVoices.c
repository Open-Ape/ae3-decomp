#include "common.h"
#include "m2c_macros.h"

s32 DIntr();
M2C_UNK EIntr();
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();
extern s32 D_0074B200;

/* Returns one status word of the last reply from the IOP; its meaning is open and nothing calls this. */
s32 Sg2Iop_getReplyWordAfterVoices(void) {
    s32 c = DIntr();
    s32 r = D_0074B200;
    if (c != 0) {
        EIntr();
    }
    return r;
}
