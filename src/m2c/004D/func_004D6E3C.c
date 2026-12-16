#include "common.h"
#include "m2c_macros.h"

u8 func_00207F84(void);
s32 func_002366F0();
float func_0026FA78(M2C_UNK *, f32);
int func_0029157C();
void func_002916D4(s32, f32);
extern M2C_UNK D_00649910;
/* matching device: convert in the FPU without a GPR round trip */
static inline f32 truncate_float(f32 value)
{
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(value) : "f"(value));
    return value;
}

void func_004D6E3C(void) {
    /* matching device: keep temp_f12 in $f12 across its uses. */
    register f32 temp_f12 asm("$f12");
    f32 temp_f20;
    f32 var_f2;

    if (func_00207F84() == 0) {
        s32 paused = func_002366F0();
        f32 step = 20.0f;
        M2C_UNK *status = &D_00649910;
        var_f2 = -20.0f;
        if (!paused) {
            /* matching device: preserve the original value in the saved float register. */
            register f32 current asm("$f20") = M2C_FIELD(status, f32 *, 8);
            __asm__("" : "+f"(current));
            temp_f12 = current - truncate_float(current / step) * step;
            __asm__("" : "+f"(temp_f12));
            if (temp_f12 > 0.0f) {
                var_f2 = -temp_f12;
            }
            temp_f20 = func_0026FA78(status, var_f2);
            func_002916D4(func_0029157C(), temp_f20);
        }
    }
}
