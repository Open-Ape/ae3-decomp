#include "common.h"
#include "m2c_macros.h"
s128 func_0031E088();

typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the VU constant register. */
register v4sf vz asm("vf0");
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
/* matching device: use the low scalar word as the new Y lane. */
static inline s128 EE_pextlw(s32 a, s128 b) { s128 result; __asm__("pextlw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b)); return result; }
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
static inline s128 EE_vmulq_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulf(15, x, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, y, 1)), x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
s128 func_0031F900(void *arg0) {
    s128 temp_s0;
    s128 temp_t7_2;
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 temp_vf3;
    s128 var_vf1;
    void **temp_t7;

    if (M2C_FIELD(arg0, u8 *, 0x380) != 0) {
        temp_s0 = M2C_FIELD(arg0, s128 *, 0x390);
        temp_t7 = M2C_FIELD(arg0, void ***, 0x8C);
        temp_t7_2 = EE_qmfc2_ni(EE_vsub_xyzw(EE_qmtc2_ni(temp_s0), EE_qmtc2_ni(M2C_FIELD(*temp_t7, s128 (**)(void **), 8)(temp_t7))));
        /* matching device: keep the zero lane in t6 for pextlw. */
        register s32 lane asm("t6") = 0;
        __asm__("" : "+r"(lane));
        temp_vf3 = EE_qmtc2_ni(EE_pcpyld(EE_pcpyud(temp_t7_2, temp_t7_2), EE_pextlw(lane, temp_t7_2)));
        temp_vf1 = EE_vmul_xyzw(temp_vf3, temp_vf3);
        temp_vf1_2 = EE_vaddy_xyw(temp_vf1, temp_vf1);
        var_vf1 = EE_vmulq_xyzw(temp_vf3, EE_vaddz_xyzw(temp_vf1_2, temp_vf1_2));
    } else {
        var_vf1 = EE_qmtc2_ni(func_0031E088(arg0));
    }
    return EE_qmfc2_ni(var_vf1);
}
