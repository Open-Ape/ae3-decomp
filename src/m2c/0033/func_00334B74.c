#include "common.h"
#include "m2c_macros.h"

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
f32 func_0036F548(void *, f32, f32);
extern s32 ***D_00697CF8;
extern u8 D_00698E48;

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
typedef float VuFloats __attribute__((vector_size(16)));
static inline f32 Random01(void)
{
    /* matching device: this file has no VU0 registers to allocate, so the two registers are named. */
    register VuFloats one __asm__("vf0");
    register VuFloats r __asm__("vf1");
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    __asm__ volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, one, 8, r);
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x;
}
static inline f32 Random(f32 low, f32 high)
{
    f32 x = Random01();
    return low + (high - low) * x;
}
#endif

#ifdef VERSION_SCPS_15096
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
    M2C_FIELD(self, f32 *, 0x120) = Random01() * 6.2831855f;
    M2C_FIELD(self, f32 *, 0x124) = 0.3490658f;
    offset = Random(-1.0f, 1.0f);
    /* matching device: read as a plain quadword, which lets the next store be scheduled with the load. */
    y = GetY((Words)M2C_FIELD(owner, u128 *, 0x600));
    M2C_FIELD(self, f32 *, 0x12C) = 0.0f;
    M2C_FIELD(self, f32 *, 0x134) = y;
    M2C_FIELD(self, f32 *, 0x130) = y;
    M2C_FIELD(self, f32 *, 0x128) = offset;
}
#else
void func_00334B74(void *self)
{
    void *owner;
    f32 zero, offset, y;
    M2C_FIELD(self, s32 *, 0x84) = 0;
    owner = M2C_FIELD(self, void **, 0x6C);
    M2C_FIELD(self, s32 *, 0x88) = 0;
    M2C_FIELD(self, s32 *, 0xC4) = 0;
    M2C_FIELD(M2C_FIELD(self, void **, 0xC0), void (**)(void *), 4)(self + 0xC0);
    func_00334A80();
    func_00334B20();
    func_0016525C(self + 0x104, 1);
    func_0031C378(D_00697CF8);
    func_00344534(owner, 2);
    M2C_FIELD(self, f32 *, 0x90) = 0.0f;
    M2C_FIELD(self, s32 *, 0x8C) = 0;
    /* matching device: reload the stored zero into f20 and clear 0xB0 independently. */
    zero = M2C_FIELD(self, volatile f32 *, 0x90);
    M2C_FIELD(self, u128 *, 0xA0) = 0;
    M2C_FIELD(self, volatile f32 *, 0xB0) = 0;
    M2C_FIELD(self, f32 *, 0x120) = func_0036F548(&D_00698E48, zero, 6.2831855f);
    M2C_FIELD(self, f32 *, 0x124) = 0.3490658f;
    offset = func_0036F548(&D_00698E48, -1.0f, 1.0f);
    y = GetY(M2C_FIELD(owner, Words *, 0x600));
    M2C_FIELD(self, f32 *, 0x12C) = zero;
    M2C_FIELD(self, f32 *, 0x128) = offset;
    /* matching device: finish both offset stores before copying the height. */
    __asm__ volatile("" : : : "memory");
    M2C_FIELD(self, f32 *, 0x130) = y;
    /* matching device: keep the two height stores in address order. */
    __asm__ volatile("" : : "r"(self));
    M2C_FIELD(self, f32 *, 0x134) = y;
}
#endif
