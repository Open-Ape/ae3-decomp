/* matching device: -fno-optimize-sibling-calls for the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_001043E8();
void func_00104470();
f32 func_001044B8();
f32 func_001062DC();
s128 func_001063BC();
s128 func_0010694C(s128, s128, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14();
_Bool func_0010E7F0();
void func_0010EFE0();
void func_00277118(s32, M2C_UNK, f32);
s32 func_0047439C();
M2C_UNK boss_Fart_construct(void *, s128, s128, void *, f32);
extern M2C_UNK D_006BE418;
extern M2C_UNK D_006BE450;

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: pack float pairs in the EE vector lanes. */
static inline s128 MakeVector(f32 x, f32 y, f32 z, f32 w) {
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
void func_004731F8(void *arg0) {
    u32 var_t6;
    u32 var_t6_2;
    u32 var_t6_3;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_v0;

    var_t6 = -1U;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, u32 *, 0x60);
    }
    switch (var_t6) {
    case 0:
        M2C_FIELD(arg0, _Bool *, 0x13A4) = 0;
        M2C_FIELD(arg0, _Bool *, 0x13A5) = 0;
        M2C_FIELD(arg0, _Bool *, 0x13A6) = 0;
        M2C_FIELD(arg0, _Bool *, 0x13A7) = 0;
        M2C_FIELD(arg0, s32 *, 0x13A8) = 0;
        M2C_FIELD(arg0, s32 *, 0x13AC) = 0;
        M2C_FIELD(arg0, s32 *, 0x13B0) = 0;
        if (func_001062DC(M2C_FIELD(arg0, s128 *, 0xF0)) >= 80.0f) {
            func_001043E8(arg0, 9, 1);
        } else {
            temp_s0 = arg0 + 0x1380;
            func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BE418);
            func_00277118(M2C_FIELD(arg0, s32 *, 0xE0), 0, 1.3f);
            func_00104470(arg0, 1);
            M2C_FIELD(arg0, _Bool *, 0x13E0) = 0U;
            M2C_FIELD(arg0, f32 *, 0x6C) = 0.1f;
            func_0010A73C(temp_s0, 0);
            func_0010A744(temp_s0, 0);
            M2C_FIELD(arg0, _Bool *, 0x13A4) = 0;
            M2C_FIELD(arg0, _Bool *, 0x13A5) = 0;
        }
        break;
    default:
        break;
    case 1:
        M2C_FIELD(arg0, s128 *, 0x100) = func_0010694C(M2C_FIELD(arg0, s128 *, 0x100), func_001063BC(M2C_FIELD(arg0, s128 *, 0xF0)), 0.3f);
        if (func_001044B8(arg0, 1) >= 0.2f) {
            func_00104470(arg0, 1);
            M2C_FIELD(arg0, s32 *, 0x74) = 0;
            M2C_FIELD(arg0, _Bool *, 0x78) = 1U;
        }
        break;
    case 2:
        func_00104470(arg0, 1);
        func_0010CD14(M2C_FIELD(arg0, s32 *, 0x5F0) + 0x1430);
        func_0010CD14(M2C_FIELD(arg0, s32 *, 0x5F0) + 0x23B0);
        temp_v0 = _Znwj(0x6A0);
        boss_Fart_construct(temp_v0, EE_qmfc2_ni(EE_vadd_xyzw((s128) M2C_FIELD(arg0, s128 *, 0xF0), EE_qmtc2_ni(MakeVector(0.0f, 11.0f, 0.0f, 0.0f)))), M2C_FIELD(arg0, s128 *, 0x100), arg0, 2.0f);
        M2C_FIELD(arg0, void **, 0x13E4) = temp_v0;
        M2C_FIELD(arg0, _Bool *, 0x1A1) = 1;
        break;
    case 3:
    case 4:
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x13E4), u8 *, 0x128) != 0) {
            M2C_FIELD(arg0, _Bool *, 0x13E0) = 1U;
        }
        if (M2C_FIELD(arg0, f32 *, 0x56C) <= func_001044B8(arg0, 1)) {
            var_t6_2 = -1U;
            if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
                var_t6_2 = M2C_FIELD(arg0, u32 *, 0x60);
            }
            if (var_t6_2 == 3) {
                temp_s0_2 = arg0 + 0x1380;
                func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BE450);
                func_00104470(arg0, 1);
                /* matching device: order the arguments of the first setter. */
                __asm__ volatile("");
                func_0010A73C(temp_s0_2, 1);
                func_0010A744(temp_s0_2, 1);
            }
        }
        if (func_0010E7F0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BE450) != 0) {
            var_t6_3 = -1U;
            if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
                var_t6_3 = M2C_FIELD(arg0, u32 *, 0x60);
            }
            if (var_t6_3 == 4) {
                func_00104470(arg0, 1);
            }
        }
        break;
    case 5:
        M2C_FIELD(arg0, _Bool *, 0x1A1) = 0;
        if (M2C_FIELD(arg0, u8 *, 0x13E0) != 0) {
            if (func_001062DC(M2C_FIELD(arg0, s128 *, 0xF0)) >= 40.0f) {
                func_001043E8(arg0, 0xE, 1);
            } else {
                func_001043E8(arg0, 0xD, 1);
            }
        } else {
            func_001043E8(arg0, func_0047439C(arg0, 0), 1);
        }
        break;
    }
}
