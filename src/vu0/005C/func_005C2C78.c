#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

_Bool func_00254304();
u128 func_0037A948();
float func_004748AC();
extern s32 D_0064943C;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
/* matching device: keep both latency slots and issue the square root before the threshold load. */
static inline f32 EE_sqrtt(f32 x) { f32 r; __asm__ volatile("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }

void func_005C2C78(void *arg0) {
    s128 temp_s0;
    s128 temp_t7;
    s128 temp_vf1;

    f32 bits = 100.0f;

    temp_t7 = M2C_FIELD(arg0, s128 *, 0x30);
    M2C_FIELD(arg0, s8 *, 0x694) = func_00254304(D_0064943C, EE_pcpyld(EE_prot3w(EE_ppacw(bits, temp_t7)), temp_t7), arg0 + 0x698);
    if (M2C_FIELD(arg0, _Bool *, 0xA79) != 0) {
        if (M2C_FIELD(arg0, s32 *, 0x6B4) == 0) {
            M2C_FIELD(arg0, s8 *, 0x694) = 0;
        }
    }
    temp_s0 = M2C_FIELD(arg0, s128 *, 0x30);
    temp_vf1 = EE_vsub_xyzw(EE_qmtc2_ni(temp_s0), EE_qmtc2_ni(func_0037A948()));
    f32 distance = EE_sqrtt(func_004748AC(EE_qmfc2_ni(temp_vf1), EE_qmfc2_ni(temp_vf1)));

    if (distance < 50.0f) {
        M2C_FIELD(arg0, _Bool *, 0x694) = 1;
    }
}
