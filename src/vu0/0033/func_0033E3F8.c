/* matching device: use VU0 for the difference and keep the conditional assignment as a branch. */
#include "common.h"
#include "mmi.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

typedef float Vec __attribute__((vector_size(16)));

static inline f32 GetX(Words v)
{
    f32 x;
    /* matching device: read X without converting the bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

extern f32 D_00635484;
extern s128 D_00710A90;
void func_0033E304(void *);
void *func_0033DB70(void *, f32);
void *func_0033E0CC(void *, u8, s32);
u128 func_0047DACC(u128, f32);
f32 func_0044C3A8(Vec);
void *func_0033E5D8(void *);

void *func_0033E3F8(void *self)
{
    u8 *o = M2C_FIELD(self, u8 **, 0x20);
    s32 mode = M2C_FIELD(o, s32 *, 0x84C);
    Vec pos = (Vec)SetY(M2C_FIELD(o, s128 *, 0x20), M2C_FIELD(o, f32 *, 0x5C));
    Vec target = M2C_FIELD(o, Vec *, 0x880);
    Vec d = __builtin_mips5900_vsub(15, target, pos, target);
    f32 y = GetX(__builtin_mips5900_prot3w((Words)d));
    s32 high = 0;
    if (200.0f <= y && (M2C_FIELD(o, s32 *, 0x840) ^ 15) != 0) {
        if ((u32)mode - 2 >= 4) {
            /* matching device: keep the assignment for modes 2 through 5 in the branch delay slot. */
            asm volatile("");
        } else {
            high = 1;
        }
    }
    if ((u8)high) {
        func_0033E304(o);
        void *result = func_0033DB70(self, 10.0f);
        if (!result)
            result = func_0033E0CC(o, 1, (s32)(D_00635484 * 40.499996f * 0.016666666f));
        return result;
    }

    s128 move = SetY(M2C_FIELD(o, s128 *, 0x210), M2C_FIELD(o, f32 *, 0x24C));
    func_0033E304(o);
    if (M2C_FIELD(o, s32 *, 0x48C) & 0x40)
        return 0;
    if (EQ128(M2C_FIELD(self, s128 *, 0x10), D_00710A90) || mode == 8) {
        f32 zero = 0.0f;
        M2C_FIELD(o, f32 *, 0x24C) = zero;
        M2C_FIELD(o, f32 *, 0x254) = zero;
        M2C_FIELD(o, f32 *, 0x250) = zero;
        M2C_FIELD(o, f32 *, 0x244) = zero;
        M2C_FIELD(o, f32 *, 0x240) = zero;
        /* matching device: finish all resets before returning. */
        asm volatile("" ::: "memory");
        return 0;
    }
    s128 flat = func_0047DACC(move, 0.0f);
    M2C_FIELD(o, s128 *, 0x210) = flat;
    M2C_FIELD(o, s128 *, 0x230) = flat;
    M2C_FIELD(o, s128 *, 0x220) = flat;
    M2C_FIELD(o, f32 *, 0x204) = 0;
    M2C_FIELD(o, f32 *, 0x200) = 0;
    f32 moveY = func_0044C3A8((Vec)move);
    M2C_FIELD(o, f32 *, 0x24C) = moveY;
    M2C_FIELD(o, f32 *, 0x254) = moveY;
    M2C_FIELD(o, f32 *, 0x250) = moveY;
    M2C_FIELD(o, f32 *, 0x244) = 0.0f;
    M2C_FIELD(o, f32 *, 0x240) = 0.0f;
    void *next = func_0033E5D8(o);
    /* matching device: preserve the common epilogue. */
    asm("" : "+r"(next));
    return next;
}
