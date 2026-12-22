#include "common.h"
#include "m2c_macros.h"

void func_003AFA28(void *, s32, void *);
void *func_003B7E88(void *, void *);
void func_003B7EC0(void *, void *);

s32 func_003B7DF0(void *arg0) {
    void *temp_v0;
    void *var_a1;
    void *var_s0;
    void *var_s2;
    void *var_s1;

    var_s2 = (u8 *)arg0 + 0x6868;
    var_a1 = M2C_FIELD(arg0, void **, 0x6874);
    var_s1 = arg0;
    if (var_a1 == var_s2) {
        goto block_2;
    }
loop_1:
    var_s0 = M2C_FIELD(var_a1, void **, 0xC);
    func_003B7EC0(var_s1, var_a1);
    var_a1 = var_s0;
    if (var_s0 != var_s2) {
        goto loop_1;
    }
block_2:
    temp_v0 = func_003B7E88(var_s1, var_a1);
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0x2C) = M2C_FIELD(var_s1, s32 *, 0x28);
    M2C_FIELD(temp_v0, s32 *, 0x20) = 1;
    func_003AFA28(temp_v0, 0, var_s2);
    func_003AFA28(var_s0, 1, var_s2);
    M2C_FIELD(var_s1, s32 *, 0x709C) = M2C_FIELD(var_s1, s32 *, 0x28);
    return 0;
}
