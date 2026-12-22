/* matching device: retain calls and separate switch arms with -fno-optimize-sibling-calls -fno-cse-skip-blocks. */
#include "common.h"
#include "m2c_macros.h"
void func_00104470();
f32 func_00105D78(s32, M2C_UNK, M2C_UNK, f32);
void func_0010A73C();
void func_0010A744();
M2C_UNK func_0010B974(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK *, f32);
void func_0010CD14();
void func_0010CD64(void *, f32);
void func_0010D080();
void func_0010EFE0();
s32 func_0036F508();
M2C_UNK func_0048BC78();
M2C_UNK func_0048BD84();
M2C_UNK func_0048BF80();
extern void *D_00631638;
extern s8 D_00631690;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_006C1DF8;
extern M2C_UNK D_006C1FE0;
extern M2C_UNK D_006C2978;
extern M2C_UNK D_006C2988;
extern M2C_UNK D_006C2990;
extern M2C_UNK D_006C2998;
extern M2C_UNK D_006C29A0;

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack float pairs in the EE vector lanes. */
static inline s128 MakeVector(f32 x, f32 y, f32 z, f32 w) {
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

void func_00489A18(void *arg0) {
    f32 temp_f0;
    f32 temp_f20;
    f32 var_f0;
    f32 var_f20;
    u32 var_t6;
    void *temp_s1;
    void *temp_s2;
    void *temp_s3;

    var_f20 = 5.5f;
    temp_f0 = func_00105D78(M2C_FIELD(arg0, s32 *, 0x2418), 0, 1, (f32) (s32) ((M2C_FIELD(arg0, f32 *, 0x2390) / M2C_FIELD(arg0, f32 *, 0x2398)) * 100.0f));
    if (temp_f0 != 0.0f) {
        var_f20 = temp_f0;
    }
    var_t6 = -1U;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, u32 *, 0x60);
    }
    switch (var_t6) {
    case 0:
        temp_s3 = arg0 + 0xDC0;
        temp_s1 = arg0 + 0xB60;
        M2C_FIELD(arg0, s32 *, 0x12C) = func_0036F508(&D_00698E48, M2C_FIELD(D_00631638, s32 *, 0xC8), M2C_FIELD(D_00631638, s32 *, 0xC4));
        temp_f20 = 2.1f;
        temp_s2 = arg0 + 0x23F0;
        func_00104470(arg0, 1);
        func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006C1FE0);
        func_0010EFE0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), s32 *, 0xE0), &D_006C1FE0);
        func_0010CD14(arg0 + 0x1AC0);
        func_0010CD64(arg0 + 0x1B40, 0.8f);
        func_0010CD64(temp_s3, 1.8f);
        func_0010CD64(arg0 + 0x1BC0, 2.0f);
        func_0010CD64(arg0 + 0x540, temp_f20);
        func_0010CD64(temp_s1, temp_f20);
        func_0010D080(temp_s1, MakeVector(0.0f, 0.0f, 460.0f, 0.0f));
        func_0010A73C(temp_s2, 0);
        func_0010A744(temp_s2, 0);
        func_0010CD14(temp_s3);
        break;
    case 1:
        func_00104470(arg0, 1);
        var_f0 = 2.1f;
block_11:
        M2C_FIELD(arg0, f32 *, 0x6C) = var_f0;
        break;
    case 2:
        D_00631690 = 1;
        func_0048BF80(arg0, 0);
        func_0010CD14(arg0 + 0x1BC0);
        func_00104470(arg0, 1);
        func_0010B974(&D_006C2988, 1, &D_006C2978, &D_006C1DF8, 40.0f);
        func_0010B974(&D_006C2990, 1, &D_006C2978, &D_006C1DF8, 40.0f);
        func_0010B974(&D_006C2998, 1, &D_006C2978, &D_006C1DF8, 40.0f);
        func_0010B974(&D_006C29A0, 1, &D_006C2978, &D_006C1DF8, 40.0f);
        var_f0 = 0.05f;
        goto block_11;
    case 3:
        func_0048BD84(arg0);
        func_00104470(arg0, 1);
        var_f0 = var_f20 - 2.1f;
        goto block_11;
    case 4:
#ifndef VERSION_SCPS_15096
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
        M2C_FIELD(arg0, _Bool *, 0x78) = 1U;
        break;
    case 5:
#endif
        M2C_FIELD(arg0, s32 *, 0x134) = 0;
        func_0048BC78(arg0);
        break;
    }
}
