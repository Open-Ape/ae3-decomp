/* matching device: folder options -Os -G0 -mvu0-use-vf1-vf31 */
#include "common.h"
/* matching device: convert in the FPU without a general register round trip. */
static inline f32 Whole(f32 x)
{
    f32 f;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(f) : "f"(x));
    return f;
}

#include "m2c_macros.h"
f32 Puppet_getAngle();
s128 senses_getTarget();
f32 angleOfDirection();
extern s128 D_00705770;
extern s128 D_00705790;
extern s128 D_007057B0;
extern s128 D_007057F0;
extern s128 D_007057D0;

typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
/* Chooses the motion for looking forward, left, right or back by the angle between the monkey and the place it suspects. */
void *monkey_LookAroundProcess_chooseLookMotion(void *arg0, void *arg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f20;
    f32 var_f1;
    s128 *var_t7;
    s128 var_t6;
    void *temp_s0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg1, void **, 4);
    temp_s0 = M2C_FIELD(temp_t7, void **, 0x14);
    temp_f20 = angleOfDirection(EE_qmfc2_ni(EE_vsub_xyzw(EE_qmtc2_ni(senses_getTarget(M2C_FIELD(temp_t7, s32 *, 0x20))), (s128) M2C_FIELD(temp_s0, s128 *, 0x40))));
    temp_f1 = temp_f20 - Puppet_getAngle(temp_s0);
    if (temp_f1 < 0.0f) {
        temp_f1_2 = temp_f1 - 3.1415927f;
        var_f1 = (temp_f1_2 - (Whole(temp_f1_2 / 6.2831855f) * 6.2831855f)) + 3.1415927f;
    } else {
        temp_f1_3 = temp_f1 + 3.1415927f;
        var_f1 = (temp_f1_3 - (Whole(temp_f1_3 / 6.2831855f) * 6.2831855f)) - 3.1415927f;
    }
    if (var_f1 > 2.3561945f) {
        var_t6 = D_00705770;
        var_t7 = &D_00705770;
    } else if (var_f1 < -2.3561945f) {
        var_t6 = D_00705790;
        var_t7 = &D_00705790;
    } else if (var_f1 > 0.7853982f) {
        var_t6 = D_007057B0;
        var_t7 = &D_007057B0;
    } else if (var_f1 < -0.785398185f) {
        var_t6 = D_007057D0;
        var_t7 = &D_007057D0;
    } else {
        var_t6 = D_007057F0;
        var_t7 = &D_007057F0;
    }
    M2C_FIELD(arg0, s128 *, 0) = var_t6;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(var_t7, s128 *, 0x10);
    return arg0;
}
