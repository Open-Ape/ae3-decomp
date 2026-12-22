#include "common.h"
#include "m2c_macros.h"

s32 func_00350988();                                /* extern */
s32 func_0036F508(M2C_UNK *, M2C_UNK, M2C_UNK);     /* extern */
f32 func_0036F548(M2C_UNK *, f32, f32);             /* extern */
extern M2C_UNK D_00698E48;
extern M2C_UNK D_00713040;

#ifdef VERSION_SCPS_15096
typedef float Vec __attribute__((vector_size(16)));

/* A random number from 0 to 1 out of the VU random register: its next value is in 1..2. */
static inline f32 random_unit(void) {
    /* matching device: this folder does not give the compiler VU registers, so name the one to use. */
    register Vec v asm("vf1");
    register Vec unit asm("vf0");
    f32 x;
    asm volatile("vrnext.x %0,R" : "=j"(v));
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v);
    /* The low word of the vector as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 random_range(f32 low, f32 high) {
    return random_unit() * (high - low) + low;
}
#else
#define random_range(low, high) func_0036F548(&D_00698E48, low, high)
#endif

void func_005B0CB8(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((func_0036F508(&D_00698E48, 0, 2) * 2) - 1);
    M2C_FIELD(arg0, f32 *, 0x60) = random_range(50.0f, 80.0f);
    M2C_FIELD(arg0, f32 *, 0x64) = random_range(1.0f, 20.0f);
    M2C_FIELD(arg0, f32 *, 0x5C) = random_range(-0.5235987f, 0.5235987f);
    M2C_FIELD(arg0, f32 *, 0x54) = random_range(-1.0471973f, 1.0471973f);
    if (func_00350988() == 4) {
        M2C_FIELD(arg0, M2C_UNK **, 0xC0) = &D_00713040;
    }
}
