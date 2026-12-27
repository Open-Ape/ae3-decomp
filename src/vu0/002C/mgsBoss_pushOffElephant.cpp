/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0.w supplies the numerator for the inverse length. */
register Vec unit asm("vf0");

/* The lookup fills four rows. Row three supplies the origin. */
struct Matrix { Vec rows[4]; };
struct Target {
    /* Placeholder slots inferred from the indirect call at 0xC. */
    virtual void first();
    virtual void second();
    virtual void third();
    virtual s32 lookup(v4si name, Matrix *matrix);
};

extern "C" {
extern v4si D_006F9B10; /* "nose" */
extern v4si D_006F9B20; /* "target0" */
void Matrix_construct(Matrix *);
f32 Vector_dot(Vec, Vec);
}

static inline f32 getY(v4si v)
{
    v4si rotated = __builtin_mips5900_prot3w(v);
    f32 y;
    /* matching device: take the low word of the rotated vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

static inline Vec setY(Vec v, f32 y)
{
    v4si low;
    /* matching device: pair the original X with the replacement height. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di high = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (Vec)__builtin_mips5900_pcpyld(high, (v2di)low);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

static inline f32 distance(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    return __builtin_sqrtf(Vector_dot(d, d));
}

/* The step that moves pos out to the given radius around center. */
static inline Vec pushOut(Vec center, Vec pos, f32 radius)
{
    Vec direction = normalized(__builtin_mips5900_vsub(15, pos, center, center));
    Vec delta = __builtin_mips5900_vmulf(15, direction, radius, direction);
    Vec edge = __builtin_mips5900_vadd(15, center, delta, center);
    return __builtin_mips5900_vsub(15, edge, pos, edge);
}

/* Keeps pos clear of the target's nose, then of its body. Returns 1 when push was set. */
extern "C" s32 mgsBoss_pushOffElephant(Vec *push, Target *target, v4si pos)
{
    Matrix body, nose;
    Matrix_construct(&body);
    Matrix_construct(&nose);

    /* matching device: both distance tests share this variable, which keeps it in f1. */
    f32 range;
    /* matching device: hold the result in t5 and clear it again before each test. */
    register s32 result asm("t5");
    s32 found = (u8)target->lookup(D_006F9B10, &nose);
    result = 0;
    if (found) {
        Vec offset = __builtin_mips5900_vmulf(15, nose.rows[2], 7.0f, offset);
        nose.rows[3] = __builtin_mips5900_vsub(15, nose.rows[3], offset, offset);
        range = distance((Vec)pos, nose.rows[3]);
        if (range < 4.0f) {
            *push = setY(pushOut(nose.rows[3], (Vec)pos, 5.0f), 0.0f);
            result = 1;
        } else {
            found = (u8)target->lookup(D_006F9B20, &body);
            result = 0;
            if (found) {
                body.rows[3] = setY(body.rows[3], getY(pos));
                range = distance((Vec)pos, body.rows[3]);
                result = 0;
                if (range < 27.0f) {
                    *push = pushOut(body.rows[3], (Vec)pos, 27.0f);
                    result = 1;
                }
            }
        }
    }
    return result;
}
