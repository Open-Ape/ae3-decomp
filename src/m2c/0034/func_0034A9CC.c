#include "common.h"
#include "m2c_macros.h"
s32 func_001C6C88();
int func_001C6CCC();
s32 func_00236878();
s32 func_00236928();
s32 func_00246F88();
int func_00350970();
int func_00350988();
M2C_UNK func_00350C18();
extern s32 D_00697CF0;
typedef struct { s128 lo, hi; } Key;
extern const Key D_00712710;
extern M2C_UNK D_00712730;
extern M2C_UNK D_00712738;

void func_0034A9CC(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;

    if (D_00697CF0 != 0) {
        var_s0 = func_00350970();
        if ((func_00236878() != 0) || (func_00236928() != 0)) {
            var_s0 = 0;
        }
        func_00350C18(sp, &D_00712730, var_s0, func_00350988(), 0);
        temp_v0 = func_00246F88(&D_00712738, func_001C6CCC());
        temp_s0 = temp_v0;
        temp_a0 = temp_v0;
        M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x0);
        M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x10);
        temp_v0_2 = func_001C6C88(temp_a0, (sp + 0x20));
        M2C_FIELD(arg0, s32 *, 0xF0) = temp_v0_2;
        if (temp_v0_2 == 0) {
            M2C_FIELD(sp, Key *, 0x20) = D_00712710;
            M2C_FIELD(arg0, s32 *, 0xF0) = func_001C6C88(temp_s0, (sp + 0x20));
        }
    }
}
