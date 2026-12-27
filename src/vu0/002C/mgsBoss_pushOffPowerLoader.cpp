#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 enables vector math. vf0.w supplies 1.0. */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* The lookup fills four rows. Row three supplies the origin. */
struct Matrix { v4si rows[4]; };
struct Target {
    /* Placeholder slots inferred from the indirect call at 0xC. */
    virtual void first();
    virtual void second();
    virtual void third();
    virtual s32 lookup(v4si, Matrix *);
};
extern "C" {
extern v4si D_006F9B00;
void Matrix_construct(Matrix *);
f32 Vector_dot(v4sf, v4sf);
}
static inline v4si setHeight(v4si pos, v4si source)
{
    v4si rotated = __builtin_mips5900_prot3w(source);
    v4si low;
    /* matching device: insert the Y lane without changing X, Z, or W. */
    s32 y;
    asm("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    /* matching device: pair the original X with the replacement height. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(pos));
    v2di high = __builtin_mips5900_pcpyud((v2di)pos, (v2di)pos);
    return (v4si)__builtin_mips5900_pcpyld(high, (v2di)low);
}
/* Calculates the step that keeps the player at least 10 units away from the middle of the power loader. */
extern "C" s32 mgsBoss_pushOffPowerLoader(v4sf *out, Target *target, v4si pos)
{
    Matrix m;
    Matrix_construct(&m);
    /* matching device: give each conditional exit a defined result in t7. */
    register s32 result asm("t7");
    s32 ok = target->lookup(D_006F9B00, &m);
    result = 0;
    if ((u8)ok) {
        v4si origin = m.rows[3];

        v4si point = setHeight(pos, origin);
        v4sf d = __builtin_mips5900_vsub(15, (v4sf)point, (v4sf)origin, (v4sf)point);
        f32 distance = __builtin_sqrtf(Vector_dot(d, d));
        result = 0;
        if (distance < 10.0f) {
            v4sf base = (v4sf)m.rows[3];
            v4sf dir = normalized(__builtin_mips5900_vsub(15, (v4sf)point, base, base));
            v4sf delta = __builtin_mips5900_vmulf(15, dir, 10.0f, dir);
            v4sf edge = __builtin_mips5900_vadd(15, base, delta, base);
            *out = __builtin_mips5900_vsub(15, edge, (v4sf)point, edge);
            result = 1;
        }
    }
    /* matching device: carry the result through the shared epilogue. */
    asm("" : "+r"(result));
    return result;
}
