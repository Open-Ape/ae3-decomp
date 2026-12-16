#include "common.h"
#include "m2c_macros.h"

s32 func_00364274();
void func_0049FEAC();
void func_00626C68();
void func_00626C70();
void func_00626D48();
void func_00626FB0();
void func_00627128();
extern M2C_UNK *D_00698020;

void func_003641C8(M2C_UNK *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *temp_a1;
    M2C_UNK *var_s0;
    s32 temp_t6;

    var_s0 = arg0;
    temp_a1 = var_s0;
    if (func_00364274(arg0) == 0) {
        var_s0 = D_00698020;
        func_00627128(sp, temp_a1, (sp + 0x10));
        temp_t6 = M2C_FIELD(var_s0, s32 *, 4);
        if (temp_t6 != M2C_FIELD(var_s0, s32 *, 8)) {
            if (temp_t6 != 0) {
                func_00626FB0(temp_t6, sp);
            }
            M2C_FIELD(var_s0, s32 *, 4) = (s32) (M2C_FIELD(var_s0, s32 *, 4) + 4);
        } else {
            func_0049FEAC(var_s0, temp_t6, sp);
        }
        var_s0 = (void *)(sp + 0x20);
        func_00626D48(M2C_FIELD(sp, s32 *, 0x0) - 0xC, var_s0);
        func_00626C70(var_s0);
        func_00626C68(sp);
    }
}
