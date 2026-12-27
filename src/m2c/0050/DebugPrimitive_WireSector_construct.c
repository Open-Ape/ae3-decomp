#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: extract the W lane as a floating-point value. */
static inline f32 getW(s128 v) {
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0);
    v4si w = __builtin_mips5900_prot3w((v4si)hi);
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"(w));
    return value;
}

extern M2C_UNK DebugPrimitive_WireSector_vtable;

/* Sets up the outline of a slice of a cylinder for the queue from a matrix, a color and an opening angle in radians. */
void DebugPrimitive_WireSector_construct(void *arg0, void *arg1, s128 arg2, f32 fparg0) {
    f32 w = getW(arg2);
    M2C_FIELD(arg0, f32 *, 0x50) = fparg0;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, _Bool *, 6) = 0;
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &DebugPrimitive_WireSector_vtable;
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg1, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
    M2C_FIELD(arg0, _Bool *, 4) = 1;
    M2C_FIELD(arg0, _Bool *, 5) = 1;
    M2C_FIELD(arg0, s128 *, 0x60) = arg2;
    if (w != 1.0f) {
        /* matching device: keep arg0 live here. */
        __asm__ volatile("" : : "r"(arg0));
        M2C_FIELD(arg0, _Bool *, 6) = 1;
    }
}
