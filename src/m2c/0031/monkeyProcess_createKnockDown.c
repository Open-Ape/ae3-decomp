#include "common.h"
#include "m2c_macros.h"

M2C_UNK monkey_KnockProcess_construct(void *, void *, s128, M2C_UNK, f32);
void *_Znwj(M2C_UNK);

void *monkeyProcess_createKnockDown(void *arg0, s128 arg1) {
    void *temp_v0;

    temp_v0 = _Znwj(0x90);
    monkey_KnockProcess_construct(temp_v0, arg0, arg1, 1, 0.0f);
    return temp_v0;
}
