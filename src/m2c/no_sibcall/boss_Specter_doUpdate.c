/* matching device: -fno-optimize-sibling-calls retains the final call and epilogue. */
/* The state numbers and vector fields are inferred from the dispatch and stores. */
#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
s128 func_001063BC(s128);
s128 func_00106AF0(s128, s128, f32);
void func_0010A474(void *, void **);
void func_0010B020(void *);
void func_0010B244(f32 *, void **);
void func_0010E974(void *);
void func_002464D0(void *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00479104(void *);
void func_004797DC(void *);
void func_00479E70(void *);
void func_0047A360(void *);
void func_0047AAB8(void *);
void func_0047B0E0(void *);
void func_0047B6AC(void *);
void func_0047BD04(void *);
void func_0047BE60(void *);
void func_0047BF34(void *);
void func_0047C0B8(void *);
void func_0047C1CC(void *);
void func_0047C318(void *);

void boss_Specter_doUpdate(void *self)
{
    void *child;
    s128 position;
    s32 step;

    func_0010A474(self + 0x2D70, self + 0x128);
    func_0010B244(self + 0x2D90, self + 0x12C);
    child = M2C_FIELD(self, void **, 0x130);
    if (child) {
        func_0010E974(child);
    }

    switch (M2C_FIELD(self, s32 *, 0x58)) {
    case 1:
        func_00479104(self);
        break;
    case 0:
    default:
        break;
    case 2:
        func_004797DC(self);
        break;
    case 3:
        func_00479E70(self);
        break;
    case 4:
        func_0047A360(self);
        break;
    case 5:
        func_0047AAB8(self);
        break;
    case 6:
        func_0047B0E0(self);
        break;
    case 7:
        M2C_FIELD(self, f32 *, 0x2024) = -100.0f;
        func_001043E8(self, 8, 1);
        break;
    case 8:
        func_0047B6AC(self);
        break;
    case 9:
        func_0047BD04(self);
        break;
    case 10:
        func_0047BE60(self);
        break;
    case 11:
        func_0047BF34(self);
        break;
    case 12:
        func_0047C0B8(self);
        break;
    case 13:
        func_0047C1CC(self);
        break;
    case 14:
        step = -1;
        if (!M2C_FIELD(self, u8 *, 0x78) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
            step = M2C_FIELD(self, s32 *, 0x60);
        }
        switch (step) {
        case 2:
            break;
        case 0:
            M2C_FIELD(self, s128 *, 0xF0) = func_0044BD3C(0.0f, M2C_FIELD(self, f32 *, 0x300), -100.0f, 0.0f);
            func_00104470(self, 1);
            break;
        case 1:
            func_00104470(self, 1);
            M2C_FIELD(self, f32 *, 0x6C) = 0.5f;
            break;
        }
        break;
    case 15:
        func_0047C318(self);
        break;
    }

    if (M2C_FIELD(self, s32 *, 0xE0)) {
        func_002464D0(self + 0x20E0);
    }
    if (M2C_FIELD(self, u8 *, 0x1B0) == 1) {
        position = M2C_FIELD(self, s128 *, 0xF0);
    } else {
        position = M2C_FIELD(self, s128 *, 0x20A0);
    }
    M2C_FIELD(self, s128 *, 0x1A0) = position;
    M2C_FIELD(self, f32 *, 0x1F0) += M2C_FIELD(self, f32 *, 0x120);
    switch (M2C_FIELD(self, s32 *, 0x2F0)) {
    case 1:
    default:
        break;
    case 2:
        M2C_FIELD(self, s128 *, 0x100) = func_00106AF0(M2C_FIELD(self, s128 *, 0x100),
                func_001063BC(M2C_FIELD(self, s128 *, 0xF0)), M2C_FIELD(self, f32 *, 0x2F8));
        break;
    case 3:
        M2C_FIELD(self, s128 *, 0x100) = func_001063BC(M2C_FIELD(self, s128 *, 0xF0));
        break;
    }
    func_0010B020(self + 0x200);
}
