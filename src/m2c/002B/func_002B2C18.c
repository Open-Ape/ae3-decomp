#include "common.h"
#include "m2c_macros.h"
f32 func_001E74AC(s32, f32);
f32 func_002ABCB4(s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
void func_0038D9CC(s32, M2C_UNK);
void func_0038DBF8(s32, f32, u8);
void func_0038EBB8(s32, f32, f32);
void func_0038EFC8(s32, f32);
extern s32 D_00692658[];
extern s32 D_006A3318;

void func_002B2C18(s32 arg0) {
    f32 temp_f20;
    /* matching device: pin temp_s2 to its original register. */
    register s32 *temp_s2 asm("s2");
    s32 *temp_s4;
    s32 temp_s1;
    s32 var_s3;

    var_s3 = 0;
    do {
        temp_s1 = var_s3 * 4;
        temp_s2 = (s32 *)(temp_s1 + arg0);

        temp_s4 = (s32 *)(temp_s1 + (u8 *)D_00692658);
        /* matching device: keep the operand in a register here. */
        __asm__("" : "+r"(temp_s2));
        if (func_0037052C(*temp_s4) & 0xFF) {
            /* matching device: constrain the lifetime of arg0. */
            __asm__("" : "+r"(arg0));
            func_0038D9CC(*temp_s2, 0xC);
            func_0038EFC8(*temp_s2, M2C_FIELD((arg0 + temp_s1), f32 *, 0x28));
            func_0038EBB8(*temp_s2, 0, (f32) var_s3 * 0.08f);
            func_0038DBF8(*temp_s2, func_002ABCB4(D_006A3318), 0);
            temp_f20 = func_002ABCB4(D_006A3318);
            func_001E74AC(func_003704E8(*temp_s4), temp_f20);
        }
        var_s3 += 1;
    } while (var_s3 < 5);
}
