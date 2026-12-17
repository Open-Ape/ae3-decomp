#include "common.h"
#include "m2c_macros.h"
f32 func_003317FC(f32);
typedef f32 (*Curve)(f32);
typedef int v4si __attribute__((vector_size(16)));

static inline s32 empty(s128 value) {
    v4si mask = __builtin_mips5900_pceqw((v4si)value, (v4si)(u128)0);
    s32 result;
    /* matching device: reduce the packed comparison to a scalar. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline f32 minFloat(f32 a, f32 b) {
    /* matching device: keep the minimum in f2, distinct from both inputs. */
    register f32 result asm("$f2");
    asm("min.s %0,%1,%2" : "=&f"(result) : "f"(a), "f"(b));
    return result;
}

/* matching device: preserve instruction order and the separate scalar registers. */
void func_0057FAAC(void *arg0, s128 arg1) {
    void *owner;
    u32 zero = 0;
    float one;
    /* matching device: issue the owner load alongside the packed comparison. */
    owner = ({
        __typeof__(M2C_FIELD(arg0, void **, 4)) loaded;
        __asm__("lw %0,%1" : "=r"(loaded) : "m"(M2C_FIELD(arg0, void **, 4)));
        loaded;
    });
    if (empty(arg1)) {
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
        M2C_FIELD(owner, Curve *, 0x440) = &func_003317FC;
    }
}
