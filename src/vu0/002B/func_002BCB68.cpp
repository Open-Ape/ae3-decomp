/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { Vec x, y, z; s128 position; };

/* Inferred from the marker lookup and the two vectors behind it. */
struct Actor {
    u8 pad[0x210];
    s128 position;
    Vec direction;
};
struct Camera {
    u8 pad[0x20];
    Vec eye, target;
};

extern "C" {
extern const Name D_006F8FE0;
void func_00441F40(Matrix *);
void func_00277D0C(Actor *, const Name *, Matrix *);
Camera *func_002BD32C(void *);
}

static inline f32 GetY(s128 v)
{
    f32 y;
    /* matching device: read the rotated low word. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline Vec WithY(s128 v, f32 y)
{
    Pair xy;
    /* matching device: replace the Y lane while keeping X, Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }

static inline Vec Cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
}

static inline Vec Normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Puts the camera one unit above the marker and points it along the level direction. */
extern "C" void func_002BCB68(Actor *self, void *owner)
{
    Camera *camera = func_002BD32C(owner);
    Matrix m;
    func_00441F40(&m);
    Name name = D_006F8FE0;
    func_00277D0C(self, &name, &m);
    Vec eye = Add(WithY(self->position, GetY(m.position) + 1.0f), m.z);
    camera->eye = eye;
    /* matching device: write XZW, then fill the unused Y lane in the same VU register. */
    Vec again, up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    again = __builtin_mips5900_vsub(13, unit, unit, again);
    again = __builtin_mips5900_vaddbc(2, unit, unit, 8, again);
    Vec ahead = Normalized(Cross(again, Cross(self->direction, up)));
    camera->target = Add(eye, Scale(ahead, 20.0f));
}
