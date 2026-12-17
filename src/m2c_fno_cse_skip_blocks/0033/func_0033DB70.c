#include "common.h"
#include "m2c_macros.h"
void func_00168D5C(void);
float func_0026FA78(M2C_UNK *, f32);
s32 func_0029157C();
void func_002916D4(s32, f32);
void *func_00326128(void *);
void *func_0033E158(void *);
void func_00344EA4(void *, f32);
s32 func_00350988();
extern M2C_UNK D_00649910;
extern f32 D_00649918;

/* matching device: retain both conversions in the FPU. */
static inline f32 truncFloat(f32 x)
{
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(x));
    return x;
}

/* matching device: disable common subexpression elimination across the skipped block. */
void *func_0033DB70(void *arg0, f32 fparg0)
{
    f32 temp_f0;
    f32 var_f12;
    f32 var_f20;
    u8 *var_s0;
    if (!(fparg0 <= 0.0f))
    {
        var_s0 = *((void **) (((s8 *) arg0) + 0x20));
        var_f20 = 20.0f;
        /* matching device: clamp with min.s before the duration update. */
        asm("min.s %0,%1,%2" : "=f"(var_f20) : "f"(fparg0), "f"(var_f20));
        func_00344EA4(var_s0, 0.0f);
        func_00168D5C();
        var_f12 = -var_f20;
        if (!((*((s32 *) (((s8 *) var_s0) + 0x470))) & 0x10))
        {
            var_f12 = 0.0f;
        }
        var_f20 = D_00649918;
        if (var_f12 != 0.0f)
        {
            temp_f0 = var_f20 - (truncFloat(var_f20 / 20.0f) * 20.0f);

            if (temp_f0 > 0.0f)
            {
                var_f12 = -temp_f0;
            }
        }
        var_f20 = func_0026FA78(&D_00649910, var_f12);
        func_002916D4(func_0029157C(), var_f20);
        if (var_f20 <= 0.0f)
        {
            if (func_00350988() != 0)
            {
                return func_00326128(var_s0);
            }
            return func_0033E158(var_s0);
        }
        return 0;
    }
    return 0;
}
