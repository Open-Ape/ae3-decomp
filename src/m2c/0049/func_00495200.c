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
void func_0010EFE0(u8 *, const char *);
void func_00168838(f32, f32);
extern const char D_006C31A0[];

/* State and vector roles are inferred from the dispatch and field accesses. */
void func_00495200(void *self)
{
    s128 zeroPair, zw, axis, zero;
    s32 offset;
    s32 state;
    void *child;
    void *target;

    state = -1;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (state) {
    case -1:
        break;
    case 0:
        func_00168838(2.0f, 0.4f);
        child = M2C_FIELD(self, void **, 0xE0);
        M2C_FIELD(child, f32 *, 0x114) = 0.0f;
        func_0010EFE0(child, D_006C31A0);
        func_00104470(self, 1);
        break;
    case 1:
        zeroPair = m2c_ee_ppacw_bits(0.0f, 0.0f);
        zw = m2c_ee_ppacw_bits(0.0f, 1.0f);
        axis = m2c_ee_ppacw(zw, zeroPair);
        zero = m2c_ee_ppacw(zeroPair, zeroPair);
        M2C_FIELD(self, s128 *, 0x100) = axis;
        M2C_FIELD(self, s128 *, 0xF0) = zero;
        func_00104470(self, 1);
        target = M2C_FIELD(self, void **, 0x134);
        M2C_FIELD(self, _Bool *, 0x7B) = 0;
        M2C_FIELD(M2C_FIELD(self, void **, 0xE0), f32 *, 0x114) = 0.08f;
        M2C_FIELD(self, f32 *, 0x6C) = 2.0f;
        func_001043E8(target, 2, 1);
        break;
    case 2:
        M2C_FIELD(self, _Bool *, 0x7B) = 1;
        func_001043E8(self, 12, 1);
        break;
    case 3:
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
}
