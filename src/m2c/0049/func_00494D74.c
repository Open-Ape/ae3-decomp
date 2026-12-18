#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
s32 func_001058B4(s32);
s32 func_00106610(s32, s32, f32);
/* The subtraction after the call uses its signed result. */
s32 func_00106668(s128, s128, s32);
s128 func_00108830(void);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD64(void *, f32);
void func_0010EFE0(u8 *, const char *);
/* Six adjacent word loads supply the indexed choice on the stack. */
struct Choices { s32 v[6]; };
extern const struct Choices D_006C3C40;
extern const char D_006C2FD0[];
extern const char D_006C31F8[];

/* State and vector roles are inferred from the dispatch and field accesses. */
void func_00494D74(void *self)
{
    s128 zeroPair, xPair, axis, zero;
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
    case 0: {
        /* matching device: set the enable argument before moving the receiver. */
        s32 on = 1;
        asm("" : : "r"(on));
        func_0010A73C(part, on);
        func_0010A744(part, 1);
        func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006C31F8);
        zeroPair = m2c_ee_ppacw_bits(0.0f, 0.0f);
        xPair = m2c_ee_ppacw_bits(0.0f, 1.0f);
        axis = m2c_ee_ppacw(zeroPair, xPair);
        zero = m2c_ee_ppacw(zeroPair, zeroPair);
        M2C_FIELD(self, s128 *, 0x100) = axis;
        M2C_FIELD(self, s128 *, 0xF0) = zero;
        func_00104470(self, 1);
        M2C_FIELD(self, _Bool *, 0x78) = 1U;
        M2C_FIELD(self, const char **, 0x74) = D_006C2FD0;
        func_0010CD64(self + 0x2570, 3.1f);
        break;
    }
    case 1:
        M2C_FIELD(self, s8 *, 0x7B) = (s8) state;
        offset = 2 - func_00106668(M2C_FIELD(self, s128 *, 0xF0), func_00108830(), 0);
        s32 index = func_001058B4(func_00106610(0, 3, M2C_FIELD(self, f32 *, 0x2674) /
                                                     M2C_FIELD(self, f32 *, 0x267C)) * 3 + offset);
        struct Choices choices = D_006C3C40;
        func_001043E8(self, choices.v[index], 1);
        M2C_FIELD(self, s8 *, 0x7B) = (s8) state;
        if (M2C_FIELD(self, f32 *, 0x14C) >= M2C_FIELD(self, f32 *, 0x1A8)) {
            func_001043E8(self, 7, 1);
        }
        break;
    }
}
