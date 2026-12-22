#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0032593C(void *, u128, void *);
void *func_00349604(void);

extern const s32 D_00697178;
extern void *D_00697CF4;
extern s32 D_006B27E8;
extern u128 D_0070D0D0;
extern s32 D_0070D0E0;

void *func_0032FBA8(void *parent)
{
    f32 initialValue;
    void *data;
    void *obj;
    /* matching device: share the floating-point zero across the allocation and constructor calls. */
    register f32 zero asm("$f21") = 0.0f;
    obj = _Znwj(0x190);
    initialValue = M2C_FIELD(M2C_FIELD(D_00697CF4, void **, 0xF0), f32 *, 0x24);
    func_0032593C(obj, D_0070D0D0, M2C_FIELD(parent, void **, 4));
    M2C_FIELD(obj, void **, 0x168) = parent;
    M2C_FIELD(obj, f32 *, 0x178) = initialValue;
    M2C_FIELD(obj, f32 *, 0x17C) = zero;
    M2C_FIELD(obj, s32 **, 0) = &D_006B27E8;
    M2C_FIELD(obj, s32 *, 0x150) = D_00697178 + 0x80;
    M2C_FIELD(obj, f32 *, 0x180) = zero;
    M2C_FIELD(obj, s32 *, 0x108) = 0x63;
    M2C_FIELD(obj, s32 *, 0x104) = 0x63;
    M2C_FIELD(obj, f32 *, 0x124) = 2.0f;
    M2C_FIELD(obj, s32 *, 0x16C) = 0;
    M2C_FIELD(obj, f32 *, 0x144) = 14.0f;
    M2C_FIELD(obj, f32 *, 0x148) = 18.1f;
#ifdef VERSION_SCPS_15096
    M2C_FIELD(obj, s32 *, 0x154) = 0x2A;
#else
    M2C_FIELD(obj, s32 *, 0x154) = 0x2B;
#endif
    M2C_FIELD(obj, s32 **, 0x158) = &D_0070D0E0;
    M2C_FIELD(obj, f32 *, 0x14C) = initialValue;
    data = func_00349604();
    M2C_FIELD(obj, s8 *, 0x98) = 0;
    M2C_FIELD(obj, void **, 0x90) = data;
    M2C_FIELD(obj, f32 *, 0x9C) = 12.0f;
    M2C_FIELD(obj, f32 *, 0xA0) = -1.0f;
    M2C_FIELD(obj, f32 *, 0xA4) = 0.11f;
    M2C_FIELD(obj, s8 *, 0xB8) = 1;
    M2C_FIELD(obj, s32 *, 0x15C) = 3;
    return obj;
}
