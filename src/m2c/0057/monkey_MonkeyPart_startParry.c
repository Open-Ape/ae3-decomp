#include "common.h"
#include "m2c_macros.h"
void monkeyParry_check();
extern s32 monkey_parryMagic;

s32 monkey_MonkeyPart_startParry(void *arg0, s32 arg1) {
    struct { int key; _Bool active; int count; s32 unused[2]; } tmp;
    s32 temp_s0;
    void **temp_a0;

    temp_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void ***, 0x64);
    tmp.key = monkey_parryMagic;
    tmp.active = 1;
    tmp.count = 0;
    temp_s0 = M2C_FIELD(*temp_a0, s32 (**)(void **, s32, void *), 0x10)(temp_a0, arg1, &tmp);
    monkeyParry_check(&tmp);
    return ((temp_s0 ^ (s32) &tmp) == 0) ? 0 : temp_s0;
}
