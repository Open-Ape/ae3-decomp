#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0032593C(void *, u128, void *);
void *func_00349604(void);
extern u8 *D_00697178;
extern void *D_00697CF4;
extern char D_006B27B8[];
extern u128 D_0070D110;

/* The owner and parameter block are inferred from the base constructor and field loads. */
void *func_0032FCEC(void *owner)
{
    void *obj = _Znwj(0x190);
    void *params = M2C_FIELD(D_00697CF4, void **, 0xF0);
    f32 value2C = M2C_FIELD(params, f32 *, 0x2C);
    f32 value34 = M2C_FIELD(params, f32 *, 0x34);
    f32 value38 = M2C_FIELD(params, f32 *, 0x38);

    func_0032593C(obj, D_0070D110, M2C_FIELD(owner, void **, 4));
    M2C_FIELD(obj, void **, 0x168) = owner;
    M2C_FIELD(obj, f32 *, 0x17C) = value34;
    M2C_FIELD(obj, f32 *, 0x180) = value38;
    M2C_FIELD(obj, f32 *, 0x178) = value2C;
    M2C_FIELD(obj, void **, 0) = D_006B27B8;
    u8 *parent = D_00697178 + 0x80;
    M2C_FIELD(obj, s32 *, 0x108) = 99;
    M2C_FIELD(obj, s32 *, 0x104) = 99;
    M2C_FIELD(obj, f32 *, 0x14C) = value2C;
    M2C_FIELD(obj, u8 **, 0x150) = parent;
    M2C_FIELD(obj, f32 *, 0x144) = 8.0f;
    M2C_FIELD(obj, s32 *, 0x16C) = 0;
    M2C_FIELD(obj, s32 *, 0x158) = 0;
    M2C_FIELD(obj, f32 *, 0x148) = 16.1f;
#ifdef VERSION_SCPS_15096
    M2C_FIELD(obj, s32 *, 0x154) = 0x2A;
#else
    M2C_FIELD(obj, s32 *, 0x154) = 0x2B;
#endif

    void *entry = func_00349604();
    M2C_FIELD(obj, s8 *, 0x98) = 0;
    M2C_FIELD(obj, void **, 0x90) = entry;
    M2C_FIELD(obj, f32 *, 0x9C) = 7.0f;
    M2C_FIELD(obj, f32 *, 0xA0) = -1.0f;
    M2C_FIELD(obj, f32 *, 0xA4) = 0.11f;
    M2C_FIELD(obj, s32 *, 0x15C) = 2;
    return obj;
}
