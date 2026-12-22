/* Static construction of a table of color keys. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 {
    u128 q;
    Vec4() {}
#ifdef VERSION_SCPS_15096
    explicit Vec4(s32) { q = 0; }
#endif
    Vec4(f32 x, f32 y, f32 z, f32 w) { q = MakeVec4(x, y, z, w); }
};

/* Field names are inferred from the values. */
struct ColorKey {
    Vec4 color;
    s32 frames; /* -1 ends the table */
};

extern "C" {
#ifdef VERSION_SCPS_15096
extern ColorKey D_00741CE0[8];
extern ColorKey D_JP_0071E920[4];
#else
extern ColorKey D_00741CE0[6];
#endif
void func_00329AF4(s32 init, s32 priority);
}

/* Constructs a table entry in place, as the initializer of a global array does. */
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

void func_00329AF4(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
#ifdef VERSION_SCPS_15096
        /* matching device: one expression per table, as below. The older code has another table here and a second one. */
        new (&D_00741CE0[0]) ColorKey((const ColorKey){ Vec4(0.0f, 0.0f, 0.0f, 1.0f), 2 }),
        new (&D_00741CE0[1]) ColorKey((const ColorKey){ Vec4(1.0f, 1.0f, 1.0f, 1.0f), 4 }),
        new (&D_00741CE0[2]) ColorKey((const ColorKey){ Vec4(0.0f, 0.0f, 0.0f, 0.9f), 6 }),
        new (&D_00741CE0[3]) ColorKey((const ColorKey){ Vec4(1.0f, 0.2f, 0.1f, 0.3f), 20 }),
        new (&D_00741CE0[4]) ColorKey((const ColorKey){ Vec4(1.0f, 0.4f, 0.1f, 0.5f), 20 }),
        new (&D_00741CE0[5]) ColorKey((const ColorKey){ Vec4(1.0f, 0.2f, 0.1f, 0.3f), 20 }),
        new (&D_00741CE0[6]) ColorKey((const ColorKey){ Vec4(1.0f, 1.0f, 1.0f, 0.0f), 8 }),
        new (&D_00741CE0[7]) ColorKey((const ColorKey){ Vec4(0), -1 });
        new (&D_JP_0071E920[0]) ColorKey((const ColorKey){ Vec4(1.0f, 0.2f, 0.1f, 0.4f), 10 }),
        new (&D_JP_0071E920[1]) ColorKey((const ColorKey){ Vec4(1.0f, 0.4f, 0.1f, 0.5f), 10 }),
        new (&D_JP_0071E920[2]) ColorKey((const ColorKey){ Vec4(1.0f, 0.2f, 0.1f, 0.3f), 10 }),
        new (&D_JP_0071E920[3]) ColorKey((const ColorKey){ Vec4(0), -1 });
#else
        /* matching device: one expression, so that every entry keeps its own temporary. The temporaries are const
           because the table is: without it the compiler orders the copies differently. */
        new (&D_00741CE0[0]) ColorKey((const ColorKey){ Vec4(1.0f, 0.2f, 0.1f, 0.3f), 4 }),
        new (&D_00741CE0[1]) ColorKey((const ColorKey){ Vec4(1.0f, 0.3f, 0.1f, 0.4f), 5 }),
        new (&D_00741CE0[2]) ColorKey((const ColorKey){ Vec4(1.0f, 0.4f, 0.1f, 0.5f), 8 }),
        new (&D_00741CE0[3]) ColorKey((const ColorKey){ Vec4(1.0f, 0.3f, 0.1f, 0.4f), 5 }),
        new (&D_00741CE0[4]) ColorKey((const ColorKey){ Vec4(1.0f, 0.2f, 0.1f, 0.3f), 4 }),
        new (&D_00741CE0[5]) ColorKey((const ColorKey){ Vec4(1.0f, 0.2f, 0.1f, 0.3f), -1 });
#endif
    }
}
