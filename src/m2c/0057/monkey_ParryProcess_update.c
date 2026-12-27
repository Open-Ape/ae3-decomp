#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_clearContext(s32);
s32 monkey_ParryProcess_updateStep(s32, void *, s32, s32);

s32 monkey_ParryProcess_update(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = monkey_ParryProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
    if (temp_v0 != 0) {
        Puppet_clearContext(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14));
    }
    return temp_v0;
}
