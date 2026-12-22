#include "common.h"
#include "m2c_macros.h"
/* matching device: this folder has no VU0 registers to allocate; the draws of the Japanese version name theirs. */
#define RANDOM_RANGE_REGISTER "vf1"
#include "random_range.h"

typedef int Words __attribute__((vector_size(16)));

static inline f32 GetY(Words v)
{
    f32 y;
    Words rotated = __builtin_mips5900_prot3w(v);
    /* matching device: extract the low word without conversion. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

void func_0016525C(u16 *, s32);
void func_0031C378(s32 ***);
void func_00334A80(void);
void func_00334B20(void);
void func_00344534(void *, s32);
extern s32 ***D_00697CF8;

void func_00334B74(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x6C);
    f32 y, offset;
    M2C_FIELD(self, s32 *, 0x84) = 0;
    M2C_FIELD(self, s32 *, 0x88) = 0;
    M2C_FIELD(self, s32 *, 0xC4) = 0;
    M2C_FIELD(M2C_FIELD(self, void **, 0xC0), void (**)(void *), 4)(self + 0xC0);
    func_00334A80();
    func_00334B20();
    func_0016525C(self + 0x104, 1);
    func_0031C378(D_00697CF8);
    func_00344534(owner, 2);
    M2C_FIELD(self, s32 *, 0x8C) = 0;
    M2C_FIELD(self, u128 *, 0xA0) = 0;
    M2C_FIELD(self, f32 *, 0x90) = 0.0f;
    M2C_FIELD(self, f32 *, 0xB0) = 0.0f;
    M2C_FIELD(self, f32 *, 0x120) = randomUpTo(6.2831855f);
    M2C_FIELD(self, f32 *, 0x124) = 0.3490658f;
    offset = randomRange(-1.0f, 1.0f);
    /* matching device: read as a plain quadword, which lets the next store be scheduled with the load. */
    y = GetY((Words)M2C_FIELD(owner, u128 *, 0x600));
    M2C_FIELD(self, f32 *, 0x12C) = 0.0f;
    M2C_FIELD(self, f32 *, 0x134) = y;
    M2C_FIELD(self, f32 *, 0x130) = y;
    M2C_FIELD(self, f32 *, 0x128) = offset;
}
