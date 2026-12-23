/* matching device: O2 schedules the task update and descriptor copy. */
#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);
s32 func_00343800(void *);
void *func_00344DA0(void *);
void func_00345520(void *, f32);
u32 func_00346498(void *, f32);
void func_00349B50(void *, const char *);
s32 func_00350FA8(s32, s32);
s32 func_00351218(void *);
extern f32 D_00635484;
extern s32 D_0070A248[2];
extern s32 D_0070A250[2];
extern M2C_UNK D_0070A258;
extern M2C_UNK D_0070A268;
extern M2C_UNK D_0070A278;
extern M2C_UNK D_0070A290;

s32 func_005839C8(void *arg0) {
    /* matching device: align the local buffers for quadword transfers. */
    u8 sp[0x90] __attribute__((aligned(16)));
    s32 *var_t6;
    s32 var_t7;
    s32 temp_v0;
    void *temp_s2;
    void *temp_t6;
    u8 *temp_v0_2;

    temp_s2 = M2C_FIELD(arg0, void **, 0x20);
    temp_t6 = M2C_FIELD(arg0, void **, 0x2C);
    M2C_FIELD(temp_s2, s32 *, 0x48C) = 0x5040;
    M2C_FIELD(temp_t6, void **, 0x64) = 0;
    M2C_FIELD(temp_s2, s32 *, 0x840) = 0x20;
    M2C_FIELD(M2C_FIELD(temp_t6, void **, 0x60), void (**)(void *), 4)(temp_t6 + 0x60);
    M2C_FIELD(arg0, s32 *, 0x60) = (s32) (D_00635484 * 5.4999986f * 0.016666666f);
    func_00345520(temp_s2, -117.0f);
    temp_v0 = func_00343800(temp_s2);
    M2C_FIELD(arg0, s8 *, 0x56) = temp_v0;
    if (temp_v0 != 0) {
        func_00346498(temp_s2, 30.0f);
    }
    if (M2C_FIELD(arg0, u8 *, 0x54) != 0) {
        func_00350FA8((s32)sp, (s32)&D_0070A258);
        func_00350FA8((s32)(sp + 0x30), (s32)&D_0070A268);
        temp_v0_2 = func_0031AF8C(func_00344DA0(temp_s2), sp, 4, 1.0f);
        M2C_FIELD(M2C_FIELD(temp_v0_2, void **, 0x140), s32 *, 0x40) = 1;
        func_0031AF8C(temp_v0_2, &M2C_FIELD(sp, M2C_UNK *, 0x30), 0, 1.0f);
        M2C_FIELD(arg0, s32 *, 0x58) = (s32) (D_00635484 * 7.4999986f * 0.016666666f);
    } else {
        func_00350FA8((s32)(sp + 0x60), (s32)&D_0070A290);
        func_0031AF8C(func_00344DA0(temp_s2), &M2C_FIELD(sp, M2C_UNK *, 0x60), 4, 1.0f);
        M2C_FIELD(arg0, s32 *, 0x58) = (s32) (D_00635484 * 1.4999989f * 0.016666666f);
    }
    func_00349B50(temp_s2 + 0x3D0, (const char *)&D_0070A278);
    M2C_FIELD(arg0, s32 *, 0x64) = (s32) (D_00635484 * 20.499998f * 0.016666666f);
    M2C_FIELD(arg0, s32 *, 0x5C) = (s32) (D_00635484 * 23.499998f * 0.016666666f);
    if (M2C_FIELD(arg0, u8 *, 0x54) != 0) {
        var_t6 = D_0070A248;
        /* matching device: constrain the lifetime of var_t6. */
        __asm__ volatile("" : "+r"(var_t6));
        var_t7 = D_0070A248[0];
    } else {
        var_t6 = D_0070A250;
        /* matching device: keep the surrounding instructions in order. */
        __asm__ volatile("");
        var_t7 = D_0070A250[0];
    }
    /* matching device: reuse the descriptor pointer register for word two. */
    register s32 high asm("t6") = var_t6[1];

    M2C_FIELD(arg0, s32 *, 0x30) = var_t7;
    M2C_FIELD(arg0, s32 *, 0x34) = high;
    return func_00351218(arg0);
}
