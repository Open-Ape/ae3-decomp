#include "common.h"
#include "m2c_macros.h"

s32 getGameValues();
s32 getAreaValues();
s32 Variables_getNumber();
void *operator_new(s32);
void BreakableEntity_construct(void *, void *);

void *BreakableEntity_create(void *arg0) {
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x249) == 0) {
        goto block_2;
    }
    M2C_FIELD(var_s1, s8 *, 0x24A) = Variables_getNumber(getGameValues(), var_s1 + 0x20);
block_2:
    if (M2C_FIELD(var_s1, u8 *, 0x248) == 0) {
        goto block_4;
    }
    M2C_FIELD(var_s1, s8 *, 0x24A) = Variables_getNumber(getAreaValues(), var_s1 + 0x20);
block_4:
    var_s0 = operator_new(0xA80);
    BreakableEntity_construct(var_s0, var_s1);
    return var_s0;
}
