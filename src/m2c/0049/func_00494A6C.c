#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
s32 func_001058B4(s32);
s32 func_00106610(M2C_UNK, M2C_UNK, f32);
s32 func_00106668(s128, s128, s32);
s128 func_00108830(void);
void func_0010A204(void);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010EFE0(void *, void *);
extern s8 D_0063189C;
extern M2C_UNK D_006C2FD0;
extern M2C_UNK D_006C31A0;

void func_00494A6C(void *self) {
    s32 index;
    s128 axis;
    s128 zeroPair, zw, forward;
    s128 zero;
    s32 offset;
    s32 state;
    void *child;
    void *part;
    void *other;

    M2C_FIELD(self, f32 *, 0x14C) = 0.0f;
    state = -1;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > M2C_FIELD(self, f32 *, 0x14C))) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (state) {
    case -1:
        break;
    case 0:
        func_0010CD9C(self + 0xF00);
        func_0010CD9C(self + 0xFE0);
        func_0010A204();
        part = self + 0x26D0;
        func_0010A73C(part, 0);
        func_0010A744(part, 0);
        child = M2C_FIELD(self, void **, 0xE0);
        M2C_FIELD(child, f32 *, 0x114) = 0;
        func_0010EFE0(child, &D_006C31A0);
        func_00104470(self, 1);
        M2C_FIELD(self, _Bool *, 0x7B) = 0;
        func_001043E8(M2C_FIELD(self, void **, 0x134), 2, 1);
        func_0010CD14(self + 0x15F0);
        func_0010CD64(self + 0x1670, 1.0f);
        func_0010CD14(self + 0x21F0);
        M2C_FIELD(self, _Bool *, 0x151) = 0;
        func_0010CD64(self + 0x720, 0.5f);
        D_0063189C = 1;
        break;
    case 1:
        zeroPair = m2c_ee_ppacw_bits(0.0f, 0.0f);
        zw = m2c_ee_ppacw_bits(0.0f, 1.0f);
        forward = m2c_ee_ppacw(zw, zeroPair);
        zero = m2c_ee_ppacw(zeroPair, zeroPair);
        M2C_FIELD(self, s128 *, 0x100) = forward;
        M2C_FIELD(self, s128 *, 0xF0) = zero;
        func_00104470(self, 1);
        M2C_FIELD(self, _Bool *, 0x78) = 1U;
        M2C_FIELD(M2C_FIELD(self, void **, 0xE0), f32 *, 0x114) = 0;
clearState:
        M2C_FIELD(self, s32 *, 0x74) = 0;
        break;
    case 2:
        func_0010CD9C(self + 0x720);
        func_00104470(self, 1);
        break;
    case 3:
        other = self + 0x26D0;
        func_0010A73C(other, 1);
        func_0010A744(other, 1);
        axis = m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 0.0f);
        M2C_FIELD(self, _Bool *, 0x7B) = 1;
        M2C_FIELD(self, s128 *, 0x100) = axis;
        func_00104470(self, 1);
        func_0010CD14(self + 0x1C70);
        M2C_FIELD(self, f32 *, 0x6C) = 5.0f;
        break;
    case 4: {
        s32 active = 1;
        /* matching device: use the call argument as the float store base. */
        register void *target asm("a0") = M2C_FIELD(self, void **, 0xE0);
        M2C_FIELD(self, u8 *, 0x151) = active;
        M2C_FIELD(target, f32 *, 0x114) = 0.08f;
        func_0010EFE0(target, &D_006C2FD0);
        func_0010CD64(self + 0x2570, 1.8f);
        func_00104470(self, 1);
        M2C_FIELD(self, _Bool *, 0x78) = 1U;
        goto clearState;
    }
    case 5:
        offset = 2 - func_00106668(M2C_FIELD(self, s128 *, 0xF0), func_00108830(), 0);
        index = func_001058B4(func_00106610(0, 3, M2C_FIELD(self, f32 *, 0x2674) /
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
