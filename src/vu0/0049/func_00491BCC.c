/* matching device: -mvu0-use-vf1-vf31 enables VU normalization. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
s32 func_001058B4(s32);
s128 func_001063BC(s128);
s32 func_00106610(s32, s32, f32);
/* The subtraction after the call uses its signed result. */
s32 func_00106668(s128, s128, s32);
s128 func_001066C0(s128, s128, f32);
void **func_00107118(s32, void *, void *, s32, s32, s32);
s128 func_00108830(void);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void **);
void func_0010EFE0(u8 *, const char *);
extern const char D_006C2F70[];

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant 1.0 for the reciprocal square root. */
register Vec unit asm("vf0");

/* State and vector roles are inferred from the dispatch and field accesses. */
void func_00491BCC(void *self)
{
    s128 value, pair;
    Vec direction, squares;
    s32 offset;
    s32 state;
    void *part;

    state = -1;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    part = self + 0x26D0;

    switch (state) {
    case -1:
        break;
    case 0:
        func_0010A73C(part, 1);
        func_0010A744(part, 1);
        func_00104470(self, 1);
        func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006C2F70);
        M2C_FIELD(self, f32 *, 0x6C) = 2.0f;
        break;
    case 1:
        func_0010CD14(func_00107118(0, self + 0x18F0, self + 0x1970, 0, 0, 0));
        func_00104470(self, 1);
        M2C_FIELD(self, _Bool *, 0x78) = 1U;
        M2C_FIELD(self, const char **, 0x74) = 0;
        break;
    case 2:
        offset = 2 - func_00106668(M2C_FIELD(self, s128 *, 0xF0), func_00108830(), 0);
        s32 index = func_001058B4(func_00106610(0, 3, M2C_FIELD(self, f32 *, 0x2674) /
                                                     M2C_FIELD(self, f32 *, 0x267C)) * 3 + offset);
        s32 choices[] = {5, 6, 7, 2, 3, 4};
        func_001043E8(self, choices[index], 1);
        M2C_FIELD(self, _Bool *, 0x7B) = 1;
        if (M2C_FIELD(self, f32 *, 0x14C) >= M2C_FIELD(self, f32 *, 0x1A8)) {
            func_001043E8(self, 7, 1);
        }
        break;
    }

    value = func_001066C0(M2C_FIELD(self, s128 *, 0x100),
                          func_001063BC(M2C_FIELD(self, s128 *, 0xF0)), 1.0f);
    /* matching device: use only the low word of the scalar zero in the X,0 pair. */
    asm("pextlw %0,%1,%2" : "=r"(pair) : "r"(0.0f), "r"(value));
    direction = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(value, value), pair);
    squares = __builtin_mips5900_vmul(15, direction, direction, direction);
    squares = __builtin_mips5900_vaddbc(11, squares, squares, 2, squares);
    squares = __builtin_mips5900_vaddbc(15, squares, squares, 4, squares);
    M2C_FIELD(self, s128 *, 0x100) = (s128)__builtin_mips5900_vmulf(
        15, direction, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, squares, 1)), direction);
}
