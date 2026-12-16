/* matching device: folder uses --param max-pending-list-length=1 for instruction scheduling. */
#include "common.h"
#include "m2c_macros.h"
int func_0029157C();
void func_0029188C(s32, M2C_UNK, f32, f32);

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_00322F6C(void *arg0, s32 arg1) {
    f32 temp_f20;
    f32 var_f0;
    u8 temp_a1;

    temp_a1 = arg1 & 0xFF;
    M2C_FIELD(arg0, s8 *, 0x34) = temp_a1;
    if (temp_a1 != 0) {
        var_f0 = EE_fminn((f32) (M2C_FIELD(arg0, f32 *, 0x38) + 0.2f), 1.0f);
    } else {
        var_f0 = EE_fmaxx((f32) (M2C_FIELD(arg0, f32 *, 0x38) - 0.05f), 0.0f);
    }
    M2C_FIELD(arg0, f32 *, 0x38) = var_f0;
    /* matching device: preserve the field read at this point. */
    temp_f20 = M2C_FIELD(arg0, volatile f32 *, 0x38);
    if (temp_f20 > 0.0f) {
        func_0029188C(func_0029157C(), 5, temp_f20, temp_f20);
    }
}
