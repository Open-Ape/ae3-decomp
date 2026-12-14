/* matching device: -fno-strict-aliasing keeps initialization stores ordered */
#include "common.h"
#include "m2c_macros.h"
s32 func_0018B5E8(void *, int);
void func_00276D7C(void *, s32, u32, s32);
extern f32 D_00635488;
extern s32 D_006AC528;
extern s32 D_006AC538;
extern s32 D_007344E0;
extern s32 D_00734720;
extern s8 D_00734968;
extern s8 D_00734970;
extern s32 *D_00734978;
extern s32 *D_00734980;

s32 func_001AAB48(void *arg0) {
    f32 speed;
    if (D_00734968 == 0) {
        D_00734968 = 1;
        D_00734978 = &D_006AC538;
    }
    if (D_00734970 == 0) {
        D_00734970 = 1;
        D_00734980 = &D_006AC528;
    }
    speed = D_00635488;
    M2C_FIELD(arg0, f32 *, 0x6F4) = speed;
    M2C_FIELD(arg0, f32 *, 0x6F0) = speed;
    M2C_FIELD(arg0, s8 *, 0x7C2) = 1;
    M2C_FIELD(arg0, M2C_UNK ***, 0x704) = &D_00734980;
    M2C_FIELD(arg0, s32 *, 0x6F8) = 0x1E;
    func_0018B5E8(arg0 + 0x708, 3);
    M2C_FIELD(arg0, s32 *, 0x664) = 0;
    M2C_FIELD(arg0, s8 *, 0x668) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x65C) = &D_007344E0;
    M2C_FIELD(arg0, s8 *, 0x66A) = 0;
    M2C_FIELD(arg0, M2C_UNK ***, 0x674) = &D_00734978;
    func_0018B5E8(arg0 + 0x680, 3);
    func_00276D7C(M2C_FIELD(arg0, void **, 0xAE8), (s32)&D_00734720, 0, 0);
    M2C_FIELD(arg0, s32 *, 0x7B8) = 0xA;
    return 0;
}
