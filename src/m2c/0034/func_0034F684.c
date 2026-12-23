#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165578();
M2C_UNK func_0034DD10();
M2C_UNK func_0034DF0C();
void *Octaword_fromText(void *, const void *);
f32 func_0036F4D4();
extern M2C_UNK D_00698E48;
extern M2C_UNK D_00712F28;

s32 func_0034F684(void *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_s0;
    void *var_s1;

    var_s1 = arg0;
    func_0034DD10(arg0);
    func_0034DF0C(var_s1, 0);
    if (M2C_FIELD(var_s1, s32 *, 0x180) == 3) {
        if (func_0036F4D4(&D_00698E48) > 0.5f) {
            var_s0 = (void *)(sp + 0x10);
            Octaword_fromText(var_s0, &D_00712F28);
            func_00165578(sp, var_s0, M2C_FIELD(var_s1, s128 *, 0x30));
        }
    }
    return M2C_FIELD(M2C_FIELD(var_s1, void **, 0), s32 (**)(void *), 0x40)(var_s1);
}
