#include "common.h"
#include "m2c_macros.h"
int func_001EEE34();
void * func_001EFA94();
s32 func_003704E8();
s32 func_0049BF08();
void func_00626C68();
void func_00626C70();
void func_00626D48();
void func_00627128();
extern M2C_UNK D_007140C8;

s32 *func_00360204(s32 arg0, M2C_UNK *arg1) {
    u8 sp[0x40] __attribute__((aligned(16)));
    M2C_UNK *temp_a2;
    M2C_UNK *var_s1;
    s32 *var_s0;

    var_s1 = arg1;
    var_s0 = (s32 *)(sp + 0x10);
    func_00627128(var_s0, &D_007140C8, (sp + 0x20));

    temp_a2 = var_s1;
    var_s1 = (M2C_UNK *)(sp + 0x30);
    func_0049BF08(sp, var_s0, temp_a2);
    func_00626D48(M2C_FIELD(sp, s32 *, 0x10) - 0xC, var_s1);
    /* matching device: preserve the block boundary before allocator cleanup. */
    while (0) {}
    func_00626C70(var_s1);
    func_00626C68(var_s0);
    {
        /* matching device: stage the value before releasing s0. */
        register __typeof__(var_s0) staged asm("s0") = func_001EFA94(func_003704E8(func_001EEE34()), sp);
        __asm__("" : "+r"(staged));
        var_s0 = staged;
    }
    func_00626D48(M2C_FIELD(sp, s32 *, 0x0) - 0xC, var_s1);
    func_00626C70(var_s1);
    func_00626C68(sp);
    return var_s0;
}
