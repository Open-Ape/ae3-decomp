#include "common.h"
#include "m2c_macros.h"

f32 func_0036F548(M2C_UNK *, f32, f32);
extern M2C_UNK D_00698E48;

#ifdef VERSION_SCPS_15096
typedef float Vec4 __attribute__((vector_size(16)));

/* A random number between two limits, drawn from the VU0 generator.
   matching device: a macro, so that each drawn number names its VU register. */
#define RANDOM_BETWEEN(low, high, reg) \
    ({ \
        register Vec4 one asm("vf0"); \
        register Vec4 drawn asm(reg); \
        f32 unit; \
        /* matching device: draw with an asm statement, so that the subtraction follows directly. */ \
        __asm__ volatile("vrnext.x %0,R" : "=j"(drawn)); \
        drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn); \
        /* matching device: read the low vector word as a float. */ \
        __asm__("sll %0,%1,0" : "=r"(unit) : "r"(drawn)); \
        (low) + ((high) - (low)) * unit; \
    })

void func_0059DB1C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1D0) != 0) {
        M2C_FIELD(arg0, f32 *, 0x5C) = RANDOM_BETWEEN(-1.2217302f, 1.2217302f, "vf1");
        M2C_FIELD(arg0, f32 *, 0x64) = RANDOM_BETWEEN(-5.0f, 15.0f, "vf2");
    } else {
        M2C_FIELD(arg0, f32 *, 0x5C) = RANDOM_BETWEEN(-0.3490658f, 0.3490658f, "vf1");
        M2C_FIELD(arg0, f32 *, 0x64) = RANDOM_BETWEEN(-13.0f, 20.0f, "vf2");
    }
    M2C_FIELD(arg0, f32 *, 0x54) = RANDOM_BETWEEN(-3.1415923f, 3.1415923f, "vf1");
}
#else
void func_0059DB1C(void *arg0) {
    f32 bound;

    if (M2C_FIELD(arg0, s8 *, 0x1D0) != 0) {
        bound = 5.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = func_0036F548(&D_00698E48, -1.2217302f, 1.2217302f);
        M2C_FIELD(arg0, f32 *, 0x64) = func_0036F548(&D_00698E48, -bound, 15.0f);
    } else {
        bound = 20.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = func_0036F548(&D_00698E48, -0.3490658f, 0.3490658f);
        M2C_FIELD(arg0, f32 *, 0x64) = func_0036F548(&D_00698E48, -13.0f, bound);
    }
    M2C_FIELD(arg0, f32 *, 0x54) = func_0036F548(&D_00698E48, -3.1415923f, 3.1415923f);
}
#endif
