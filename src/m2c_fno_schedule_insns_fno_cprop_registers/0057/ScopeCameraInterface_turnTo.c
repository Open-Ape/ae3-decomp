#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
f32 easeInOutEarly(f32);
typedef f32 (*Curve)(f32);

static inline f32 minFloat(f32 a, f32 b) {
    /* matching device: keep the minimum in f2, distinct from both inputs. */
    register f32 result asm("$f2");
    asm("min.s %0,%1,%2" : "=&f"(result) : "f"(a), "f"(b));
    return result;
}

/* Blends the current aim toward the slingshot target over 0.25 seconds, or cancels the assisted turn when given a zero
 * vector. */
/* matching device: preserve instruction order and the separate scalar registers. */
void ScopeCameraInterface_turnTo(void *arg0, s128 arg1) {
    void *owner;
    u32 zero = 0;
    float one;
    /* matching device: issue the owner load alongside the packed comparison. */
    owner = ({
        __typeof__(M2C_FIELD(arg0, void **, 4)) loaded;
        __asm__("lw %0,%1" : "=r"(loaded) : "m"(M2C_FIELD(arg0, void **, 4)));
        loaded;
    });
    if (sameNameAsm3(arg1, 0)) {
        /* matching device: store zero from the floating-point register. */
        __asm__("swc1 %1,%0" : "=m"(M2C_FIELD(owner, f32 *, 0x438)) : "f"(0.0f));
        M2C_FIELD(owner, f32 *, 0x444) = 0.0f;
        M2C_FIELD(owner, f32 *, 0x44C) = zero;
        M2C_FIELD(owner, f32 *, 0x448) = 0.0f;
        M2C_FIELD(owner, f32 *, 0x43C) = 0.0f;
    } else {
        M2C_FIELD(owner, s128 *, 0x450) = arg1;
        one = 1.0f;
        M2C_FIELD(owner, f32 *, 0x44C) = zero;
        M2C_FIELD(owner, f32 *, 0x438) = minFloat(zero, 0.25f);
        M2C_FIELD(owner, f32 *, 0x448) = one;
        M2C_FIELD(owner, f32 *, 0x444) = one;
        M2C_FIELD(owner, f32 *, 0x43C) = 0.25f;
        M2C_FIELD(owner, Curve *, 0x440) = &easeInOutEarly;
    }
}
