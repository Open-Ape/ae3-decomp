/* matching device: --param max-pending-list-length=4 */
#include "common.h"
/* matching device: convert to an integer and back in the FPU. */
static inline f32 Whole(f32 x)
{
    f32 f;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(f) : "f"(x));
    return f;
}

#include "m2c_macros.h"
extern f32 D_00635484;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
f32 func_003320BC(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 var_f0;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x10) + (fparg0 / D_00635484);
    if (temp_f1 < 0.0f) {
        temp_f1_2 = temp_f1 - 3.1415927f;
        var_f0 = (temp_f1_2 - (Whole(temp_f1_2 / 6.2831855f) * 6.2831855f)) + 3.1415927f;
    } else {
        temp_f1_3 = temp_f1 + 3.1415927f;
        var_f0 = (temp_f1_3 - (Whole(temp_f1_3 / 6.2831855f) * 6.2831855f)) - 3.1415927f;
    }
    temp_f1_4 = EE_fminn(EE_fmaxx(var_f0, fparg1), fparg2);
    temp_f0 = temp_f1_4;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, f32 *, 0x10) = temp_f1_4;
    M2C_FIELD(arg0, f32 *, 0x18) = temp_f1_4;
    M2C_FIELD(arg0, f32 *, 0x14) = temp_f1_4;
    return temp_f0;
}
