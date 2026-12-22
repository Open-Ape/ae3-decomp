/* matching device: -fforce-addr keeps table bases separate from indexed loads. */
#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, s32, f32);
const void *func_0034367C(void *, const void *, s32);
void *func_00344D90(void *);
void *func_00344DA0(void *);
int func_00350970(void);
int func_00350988(void);
s32 func_00350FA8(void *, const void *);
s32 func_00351218(void *);
extern f32 D_00635484;
extern f32 D_00697000, D_00697004, D_0069700C;
extern const s32 D_0070FFD8[2];
extern M2C_UNK D_0070FFE0;
extern M2C_UNK D_0070FFF0;
extern const u8 D_00710190[];

/* matching device: form the second name address before loading the owner argument. */
static inline s8 *offset_base(u8 *p)
{
    return (s8 *)p;
}

void func_005A5C0C(void *self)
{
    u8 *actor;
    u8 names[0x60] __attribute__((aligned(16)));
    f32 value;
    f32 scale;
    u8 *owner;
    u8 *target;

    actor = M2C_FIELD(self, u8 **, 0x20);
    M2C_FIELD(actor, s32 *, 0x840) = 0x15;
    if (actor[0x47E]) {
        func_00350FA8(names, &D_0070FFE0);
        func_0031AF8C(func_00344DA0(actor), names, M2C_FIELD(self, s32 *, 0x34), 3.0f);
    } else {
        if (func_00350988() != 3 || (scale = 1.5f, func_00350970() != 1))
            scale = 1.0f;
        func_00350FA8(offset_base(names) + 0x30, func_0034367C(actor, &D_0070FFF0, -1));
        void *task = func_0031AF8C(func_00344DA0(actor), offset_base(names) + 0x30, M2C_FIELD(self, s32 *, 0x34), scale);
        M2C_FIELD(M2C_FIELD(task, void **, 0x140), s32 *, 0x40) = 1;
    }
    M2C_FIELD(self, s32 *, 0x48) = 0;
    if (func_00350988() == 6)
        M2C_FIELD(self, s32 *, 0x4C) = (s32)((D_00635484 * 28.499998f) * 0.016666666f);

    owner = M2C_FIELD(self, u8 **, 0x20);
    s32 index = func_00350970() * 0x3F + 0x15;
    s32 offset = (index + M2C_FIELD(owner, s32 *, 0x844)) * 4;
    /* matching device: keep the lookup base in t7 so the index is the second addend. */
    register const u8 *base asm("t7") = D_00710190;
    __asm__("" : "+r"(base));
    base += offset;
    value = *(const f32 *)(base + 0x4C);
    target = M2C_FIELD(M2C_FIELD(func_00344D90(owner), void **, 8), u8 **, 0x148);
    M2C_FIELD(self, s32 *, 0x2C) = D_0070FFD8[0];
#ifdef VERSION_SCPS_15096
    M2C_FIELD(target, f32 *, 0x30) = value * D_00697000 / D_0069700C;
#else
    M2C_FIELD(target, f32 *, 0x30) = value * D_00697004;
#endif
    M2C_FIELD(self, s32 *, 0x30) = D_0070FFD8[1];
    M2C_FIELD(self, f32 *, 0x44) = -1.0f;
    func_00351218(self);
}
