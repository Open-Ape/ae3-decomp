#include "common.h"
#include "m2c_macros.h"

/* matching device: convert to an integer and back in the same FPU register. */
static inline f32 Whole(f32 x)
{
    f32 f;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(f) : "f"(x));
    return f;
}
f32 Puppet_getAngle(void *);
void Puppet_setAngle(void *, f32);
void Puppet_applyMotions();
s32 Puppet_setMotion(void *, void *, s32, s32, f32);
f32 Puppet_getMotionLength(void *, s32, s32);

/* Turns the monkey a bit further in every frame while its motion plays; ends only on a wish to stop. */
s32 monkey_RouteSpinProcess_update(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f0;
    void *temp_s1;
    s32 var_v0;

    u8 second = (arg1 >> 1) & 1;

    temp_s1 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x14);
    if ((arg1 & 1) || (second & 0xFF)) {
        var_v0 = 1;
    } else {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x34);

        if (temp_f1 < 0.0f) {
            if (Puppet_setMotion(temp_s1, arg0 + 0x10, 0, 0, 0.0f) != 0) {
                Puppet_applyMotions(temp_s1);
            }
            Puppet_getMotionLength(temp_s1, 0, 0);
            var_f0 = Puppet_getAngle(temp_s1);
        } else {
            temp_f0 = temp_f1 + M2C_FIELD(arg0, f32 *, 0x30);
            var_f0 = temp_f0 - (Whole(temp_f0 / 6.28318548f) * 6.28318548f);
        }
        M2C_FIELD(arg0, f32 *, 0x34) = var_f0;

        /* matching device: reload the stored angle before the final call. */
        __asm__("" : "+r"(arg0));
        Puppet_setAngle(temp_s1, M2C_FIELD(arg0, f32 *, 0x34));
        var_v0 = 0;
    }
    return var_v0;
}
