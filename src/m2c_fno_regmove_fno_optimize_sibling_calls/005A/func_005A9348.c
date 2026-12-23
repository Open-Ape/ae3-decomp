#include "common.h"
#include "m2c_macros.h"
void func_0020C0F8(f32, f32, f32, f32);
void func_00348C24(void *, s32);
void func_00349B2C(void *, const void *);
s32 func_00351218(void *);
f32 func_0044C3A8(u128);
u128 func_0047DACC(u128, f32);
extern M2C_UNK D_00710748;

typedef struct { s32 a; s32 b; } Pair;
extern const Pair D_00710858;

/* matching device: retain separate pair loads and the final call frame. */
s32 func_005A9348(void *arg0) {
    f32 value;
    s128 vector;
    void *owner;
    void *self;
    void *member;

    self = arg0;
    owner = M2C_FIELD(arg0, void **, 0x20);
    vector = func_0047DACC(0, 0.0f);
    member = owner + 0x3D0;
    M2C_FIELD(owner, f32 *, 0x204) = 0.0f;
    M2C_FIELD(owner, s128 *, 0x210) = vector;
    M2C_FIELD(owner, s128 *, 0x230) = vector;
    M2C_FIELD(owner, s128 *, 0x220) = vector;
    M2C_FIELD(owner, f32 *, 0x200) = 0.0f;
    value = func_0044C3A8((u128)(s128)0);
    M2C_FIELD(owner, f32 *, 0x240) = 0.0f;
    M2C_FIELD(owner, f32 *, 0x24C) = value;
    M2C_FIELD(owner, f32 *, 0x254) = value;
    M2C_FIELD(owner, f32 *, 0x250) = value;
    M2C_FIELD(owner, f32 *, 0x244) = 0.0f;
    func_00348C24(member, (M2C_FIELD(self, _Bool *, 0xA0) == 0) ? 4 : 3);
    func_00349B2C(member, &D_00710748);
    func_0020C0F8(0.3f, 2.0f, 1.0f, 0.0f);
    Pair *out = (Pair *)((u8 *)self + 0x2C);
    *out = D_00710858;
    return func_00351218(self);
}
