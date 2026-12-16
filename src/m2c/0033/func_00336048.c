#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0032593C(void *, s128, s32);

extern s32 D_00697208;
extern u8 D_006B2F28[];
extern s128 D_0070EB10;
extern u8 D_0070EB20[];

void *func_00336048(s32 arg)
{
    void *object = _Znwj(0x170);
    s32 base;

    func_0032593C(object, D_0070EB10, arg);
    M2C_FIELD(object, s8 *, 0xB8) = 1;
    f32 zero = 0.0f;
    M2C_FIELD(object, f32 *, 0x128) = zero;
    M2C_FIELD(object, f32 *, 0x14C) = zero;
    M2C_FIELD(object, _Bool *, 0x98) = 0;
    M2C_FIELD(object, void **, 0) = D_006B2F28;

    base = D_00697208;
    M2C_FIELD(object, u32 *, 0x150) = base + 0xC0;
    M2C_FIELD(object, u32 *, 0x120) = base + 0xD0;
    M2C_FIELD(object, f32 *, 0x124) = 2.0f;
    M2C_FIELD(object, f32 *, 0x144) = 10.0f;
    M2C_FIELD(object, f32 *, 0x148) = 14.0f;
    M2C_FIELD(object, void **, 0x90) = D_0070EB20;
    M2C_FIELD(object, f32 *, 0x9C) = 6.0f;
    M2C_FIELD(object, f32 *, 0xA0) = 15.0f;
    M2C_FIELD(object, f32 *, 0xA4) = 1.0f;
    return object;
}
