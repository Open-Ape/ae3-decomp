/* matching device: folder options -Os -G0 -mno-check-zero-division -fno-cse-skip-blocks -fno-sched-interblock --param max-pending-list-length=2 */
#include "common.h"
#include "m2c_macros.h"

/* matching device: convert the frame quotient to an integer and back in the FPU. */
static inline f32 convert_frame(f32 x)
{
    f32 v;
    __asm__ ("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(v) : "f"(x));
    return (f32)v;
}

void func_00167918(void *arg0, void *arg1, f32 fparg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_3;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f2;
    f32 var_f3;
    f32 var_f5;
    f32 var_f6;
    s32 temp_f1_2;
    u8 temp_a1;
    u8 temp_t6;

    var_f5 = 1.0f;
    var_f3 = 0.0f;
    var_f2 = 0.0f;
    var_f6 = 1.0f;
    if (M2C_FIELD(arg1, s32 *, 0x374) != 0) {
        temp_a1 = M2C_FIELD(arg1, u8 *, 0x368);
        temp_t6 = M2C_FIELD(arg1, u8 *, 0x369);
        temp_f4 = (f32) (temp_a1 * temp_t6);
        var_f0 = 0.0f;
        if (temp_f4 > 0.0f) {
            temp_f1 = (f32) M2C_FIELD(arg0, s32 *, 0x1C) + (temp_f4 * M2C_FIELD(arg0, f32 *, 0x18) * fparg0);
            var_f0 = temp_f1 - (convert_frame(temp_f1 / temp_f4) * temp_f4);
        }
        if (temp_a1 != 0) {
            if (temp_t6 != 0) {
                temp_f1_2 = (s32) var_f0;
                temp_f0 = 1.0f / (f32) temp_a1;
                temp_f1_3 = 1.0f / (f32) temp_t6;
                var_f2 = (f32) (temp_f1_2 % (s32) temp_a1) * temp_f0;
                var_f3 = (f32) (temp_f1_2 / (s32) temp_a1) * temp_f1_3;
                var_f6 = var_f2 + temp_f0;
                var_f5 = var_f3 + temp_f1_3;
            }
        }
    }
    M2C_FIELD(arg0, f32 *, 0xAC) = var_f5;
    M2C_FIELD(arg0, f32 *, 0xA0) = var_f2;
    /* matching device: constrain the lifetime of arg0. */
    __asm__("" : "+r"(arg0) :  : "memory");
    M2C_FIELD(arg0, f32 *, 0xA4) = var_f3;
    M2C_FIELD(arg0, f32 *, 0xA8) = var_f6;
}
