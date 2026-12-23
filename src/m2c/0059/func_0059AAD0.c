#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, s32, f32);
void func_00344798(void *);
void *func_00344DA0(void *);
void func_00345520(void *, f32);
s32 func_00350FA8(s32, s32);
s32 func_00351218(void *);
extern const s32 D_0070E880[2];
extern M2C_UNK D_0070E888;

s32 func_0059AAD0(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    /* matching device: pin temp_s1 to its original register. */
    register void *temp_s1 asm("s1");

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    /* matching device: constrain the lifetime of temp_s1. */
    __asm__("" : "+r"(temp_s1));
    M2C_FIELD(temp_s1, s32 *, 0x48C) = 0x40;
    M2C_FIELD(temp_s1, s32 *, 0x840) = 0x13;
    func_00344798(temp_s1);
    func_00345520(temp_s1, -117.0f);
    func_00350FA8((s32)sp, (s32)&D_0070E888);
    func_0031AF8C(func_00344DA0(temp_s1), sp, 4, 0.0f);
    M2C_FIELD(arg0, f32 *, 0x34) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x38) = -1.0f;
    M2C_FIELD(arg0, s128 *, 0x50) = 0;
    M2C_FIELD(arg0, s128 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) D_0070E880[0];
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) D_0070E880[1];
    return func_00351218(arg0);
}
