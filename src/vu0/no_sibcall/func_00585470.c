/* matching device: folder options -Os -G0 -mvu0-use-vf1-vf31 -fno-optimize-sibling-calls */
#include "common.h"
#include "m2c_macros.h"

s32 func_0034C7F0(void *, s128, s128, s32, f32, f32);
extern M2C_UNK D_0070A330;

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the VU constant register for reciprocal length. */
register v4sf vz asm("vf0");
#define EE_qmfc2_ni(a) ((s128)(a))
static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
static inline s128 EE_vmulq_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulf(15, x, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, y, 1)), x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
void func_00585470(void *arg0, void *arg1) {
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 temp_vf2;
    s128 var_vf1;

    if (arg1 == NULL) {
        var_vf1 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s128 *, 0xA0);
    } else {
        temp_vf2 = EE_vsub_xyzw((s128) M2C_FIELD(arg1, s128 *, 0x20), (s128) M2C_FIELD(arg0, s128 *, 0x10));
        temp_vf1 = EE_vmul_xyzw(temp_vf2, temp_vf2);
        temp_vf1_2 = EE_vaddy_xyw(temp_vf1, temp_vf1);
        var_vf1 = EE_vmulq_xyzw(temp_vf2, EE_vaddz_xyzw(temp_vf1_2, temp_vf1_2));
    }
    func_0034C7F0(M2C_FIELD(arg0, void **, 4), M2C_FIELD(arg0, s128 *, 0x10), EE_qmfc2_ni(var_vf1), (s32)&D_0070A330, 100.0f, 1.0f);
}
