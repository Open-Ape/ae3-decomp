/* matching device: -mvu0-use-vf1-vf31 for the matrix operations and the VU constant. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix { Vec r[4]; };
/* matching device: accumulate the transform in the VU accumulator. */
static inline Vec transform(Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, m.r[0]);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, p);
}

/* matching device: vf2 is pinned for the axis, which is built by two partial writes (XYW, then Z). */
static inline Vec axisZ()
{
    register Vec v asm("vf2");
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

/* matching device: use a separate product and scale the input by Q. */
static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
struct Model { u8 pad[64]; Vec pos; };
struct Owner { u8 pad[0x14]; Model *model; };
struct Self { void *vt; Owner *owner; };
struct Camera {
    virtual ~Camera();
    virtual void get(Matrix *);
    virtual s32 lookup(u128, Matrix *);
    u8 pad[0x2C];
    Vec pos;
};
extern "C" {
void Matrix_construct(Matrix *);
Camera *getPlayer();
extern u128 D_00707340;

/* Returns the point to which a monkey dodges: sideways to the line to the player, on the side where he is not facing. */
Vec monkey_SpinGuardProcess_getDodgePoint(Self *self, f32 distance)
{
    u128 base = (u128)self->owner->model->pos;
    Matrix m;
    Matrix_construct(&m);
    getPlayer()->lookup(D_00707340, &m);
    Vec pos = getPlayer()->pos;
    Vec forward = transform(m, axisZ());
    Vec d = __builtin_mips5900_vsub(15, pos, (Vec)base, (Vec)base);
    Words xy;
    /* matching device: flatten the displacement with a floating Y coordinate. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(d));
    Pair zw = __builtin_mips5900_pcpyud((Pair)d, (Pair)d);
    Vec flat = (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
    Vec dir = normalize(flat);

    /* matching device: define XZW and Y separately before taking the cross product. */
    Vec up;
    asm("" : "=j"(up));
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    Vec side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(dir, up), up, dir);
    Vec dot = __builtin_mips5900_vmul(15, side, forward, forward);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 x;
    /* matching device: extract the sign test operand from X. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(dot));
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    Vec normal = __builtin_mips5900_vmove(15, side, side);
    if (x > 0.0f)
        normal = __builtin_mips5900_vsub(15, zero, side, side);
    Vec offset = __builtin_mips5900_vmulf(15, normal, distance, normal);
    return __builtin_mips5900_vadd(15, (Vec)base, offset, offset);
}
}
