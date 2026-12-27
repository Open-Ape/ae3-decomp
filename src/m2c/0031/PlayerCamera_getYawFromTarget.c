#include "common.h"
#include "game/movies/PlayerCamera.h"

/* matching device: truncate in the FPU without a general register round trip. */
static inline f32 Whole(f32 x)
{
    f32 f;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(f) : "f"(x));
    return f;
}

typedef long long v2di __attribute__((vector_size(16)));
typedef struct Object Object;
u128 PlayerCamera_getRotatedTargetDirection(Object *);
f32 playerCamera_angleOf(f32, f32);

/* matching device: extract a float from the low word of a packed vector. */
static inline f32 LowWord(u128 v)
{
    f32 value;
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

/* Returns the target heading plus the configured and supplied yaw offsets, wrapped to the range from -pi to pi
 * radians, or zero without a target. */
f32 PlayerCamera_getYawFromTarget(PlayerCamera *self, f32 offset)
{
    u128 direction;
    u128 upper;
    register f32 x asm("t6"); /* matching device: keep the first component in t6. */
    f32 angle;
    f32 result;

    if ((s32)self->target != 0) {
        direction = PlayerCamera_getRotatedTargetDirection(self);
        x = LowWord(direction);
        __asm__("" : "+r"(direction) : "r"(x)); /* matching device: extract x before shifting. */
        upper = (u128)__builtin_mips5900_pcpyud((v2di)direction, (v2di)(u128)0);
        angle = playerCamera_angleOf(LowWord(upper), x) + offset;
        if (angle < 0.0f) {
            f32 shifted = angle - 3.1415927f;
            result = shifted - Whole(shifted / 6.2831855f) * 6.2831855f + 3.1415927f;
        } else {
            f32 shifted = angle + 3.1415927f;
            result = shifted - Whole(shifted / 6.2831855f) * 6.2831855f - 3.1415927f;
        }
    } else {
        result = 0.0f;
    }
    return result;
}
