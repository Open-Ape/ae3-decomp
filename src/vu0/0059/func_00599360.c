#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0();
void func_00349B2C();
void func_00349C1C();
s32 func_00350FA8();
s32 func_00351218();
typedef int v4si __attribute__((vector_size(16)));
s128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0047DACC(u128, f32);
extern M2C_UNK D_0070E560;
extern M2C_UNK D_0070E580;
extern M2C_UNK D_0070E590;
typedef struct { s32 a, b; } Pair;
extern const Pair D_0070E608;
extern M2C_UNK D_0070E610;

typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
s32 func_00599360(void *arg0) {
    u8 sp[0x60] __attribute__((aligned(16)));
    s128 temp_s0_2;
    void *temp_s0;
    void *temp_s2;
    void *temp_t7;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x24;
    M2C_FIELD(temp_s0, s32 *, 0x48C) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x48C) | 0x20);
    func_00350FA8(sp, &D_0070E610);
    func_00350FA8((sp + 0x30), &D_0070E590);
    temp_v0 = func_0031AF8C(func_00344DA0(temp_s0), sp, 4, 1.0f);
    M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x140), s32 *, 0x40) = 1;
    func_0031AF8C(temp_v0, (sp + 0x30), 0, 1.0f);
    temp_t7 = M2C_FIELD(arg0, void **, 0x20);
    temp_s2 = temp_t7 + 0x3D0;
    temp_s0_2 = func_0047DACC(M2C_FIELD(temp_t7, s128 *, 0x20), M2C_FIELD(temp_t7, f32 *, 0x5C));
    v4sf offset = (v4sf)func_0044BD3C(0.0f, 25.0f, 0.0f, 0.0f);
    /* matching device: keep the two add operands distinct. */
    __asm__("" : "+r"(temp_s0_2) : "r"(offset));
    func_00349C1C(temp_s2, &D_0070E560, EE_qmfc2_ni(EE_vadd_xyzw(EE_qmtc2_ni(temp_s0_2), EE_qmtc2_ni(offset))), 0);
    func_00349B2C(temp_s2, &D_0070E580);
    M2C_FIELD(arg0, Pair *, 0x2C) = D_0070E608;
    return func_00351218(arg0);
}
