#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void *func_00344D90(void *);
void func_00332428(void *, s32);
void func_003497A8(void *, s32);
void func_0034823C(void *, s32);
s32 func_00350FA8();
s32 func_00351218();
extern s32 D_00710E48[];
extern s32 D_00710E50;

s32 func_005ACC08(void *arg0) {
    u8 sp[0x30];
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x17;
    M2C_FIELD(temp_s0, s32 *, 0x8B8) = 1;
    {
        void *motion = (u8 *)temp_s0 + 0x3D0;
        /* matching device: preserve the neighboring load and store order. */
        __asm__("" : "+r"(motion));
        func_00332428((u8 *)temp_s0 + 0x2E8, 1);
        func_003497A8(motion, 2);
        func_0034823C(motion, 7);
    }
    func_00350FA8(sp, &D_00710E50);
    func_0031AF8C(M2C_FIELD(func_00344D90(temp_s0), void **, 8), sp, 2, 1.0f);
    {
        s32 a = D_00710E48[0];
        s32 c = D_00710E48[1];
        M2C_FIELD(arg0, s32 *, 0x2C) = a;
        M2C_FIELD(arg0, s32 *, 0x30) = c;
    }
    return func_00351218(arg0);
}
