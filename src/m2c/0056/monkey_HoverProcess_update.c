#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK monkeyBody_findTriangle();
s32 monkey_HoverProcess_updateStep();

/* Runs one frame of the attack in flight and finds the ground under the monkey again when it is over. */
s32 monkey_HoverProcess_update(void *arg0, s32 arg1) {
    s32 ret;
    s32 *p8 = (s32 *)((u8 *)arg0 + 8);

    if (*p8 == 0) {
        return 2;
    }
    ret = monkey_HoverProcess_updateStep(p8, arg0, (u8 *)arg0 + 0x10, arg1);
    if (ret != 0) {
        monkeyBody_findTriangle(M2C_FIELD(arg0, M2C_UNK ***, 4), 0);
    }
    return ret;
}
