#include "common.h"
#include "m2c_macros.h"
void *func_001652F0(u16 *);
void *func_0031AF8C(void *, void *, s32, f32);
void func_00332428(void *, s32);
void func_0033E2AC(void *, s32);
s32 func_00343800(void *);
void *func_00344DA0(void *);
void func_003482C0(void *, void *, M2C_UNK, M2C_UNK *, f32);
void func_003497A8();
s32 func_00350FA8(s32, s32);
s32 func_00351218(void *);
typedef struct {
    s32 a, b;
} StatePair;
extern const StatePair D_007109B8;
extern M2C_UNK D_007109C0;
extern M2C_UNK D_007109D0;

void func_005AA134(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    M2C_UNK *name;
    s32 mode;
    void *owner;
    void *self;

    self = arg0;
    owner = M2C_FIELD(arg0, void **, 0x20);
    mode = M2C_FIELD(arg0, s32 *, 0x40);
    M2C_FIELD(owner, s32 *, 0x48C) = 0xD258;
    if (mode == 0) {
        M2C_FIELD(owner, s32 *, 0x48C) = 0xD278;
    } else {
        if (mode != 1) {

            M2C_FIELD(sp, s16 *, 0) = -1;
            M2C_FIELD(sp, s16 *, 2) = -1;
            func_003482C0(owner + 0x3D0, sp, 3, &D_007109D0, 1.0f);
            M2C_FIELD(func_001652F0((u16 *)sp), s16 *, 2) = 2;
        }
        if (func_00343800(owner) != 0) {
            func_0033E2AC(owner, 4);
        }
    }
    M2C_FIELD(owner, s32 *, 0x8B8) = 0;
    name = (M2C_UNK *)(sp + 0x10);
    M2C_FIELD(owner, s32 *, 0x840) = 0x1C;
    func_00350FA8((s32)name, (s32)&D_007109C0);
    func_0031AF8C(func_00344DA0(owner), name, 0, 1.0f);
    M2C_FIELD(self, s32 *, 0x44) = 0;
    func_00332428(owner + 0x2E8, 9);
#ifdef VERSION_SCPS_15096
    func_003497A8(owner + 0x3D0, 0x22);
#else
    func_003497A8(owner + 0x3D0, 0x23);
#endif
    M2C_FIELD(self, StatePair *, 0x2C) = D_007109B8;

    func_00351218(self);
}
