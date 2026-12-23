#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
int func_00350970();
int func_00350988();
M2C_UNK func_00350C18();
M2C_UNK BusterEntity_construct(s32, s32, void *, s128, s128, s32, f32, f32);
extern s32 D_00697C34;
extern M2C_UNK D_00712A68;
extern M2C_UNK D_00712A88;

s32 func_0034C7F0(void *arg0, s128 arg1, s128 arg2, s32 arg3, f32 fparg0, f32 fparg1) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = 0;
    if (D_00697C34 == 0) {
        temp_s0 = func_00350970();
        func_00350C18(sp, &D_00712A68, temp_s0, func_00350988(), &D_00712A88);
        {
            /* matching device: stage the value before releasing a0. */
            register __typeof__(temp_v0) staged asm("a0") = (s32)_Znwj(0x120);

            temp_v0 = staged;
        }
        BusterEntity_construct(temp_v0, *M2C_FIELD(arg0, s32 **, 4), sp, arg1, arg2, arg3, fparg0, fparg1);
        var_v0 = temp_v0;
    }
    return var_v0;
}
