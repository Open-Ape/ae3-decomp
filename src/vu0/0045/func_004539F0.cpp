#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 matrix transform. */
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline Vec Transform(const Matrix *m, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, m->row[0], v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[1], v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, m->row[3], v, 8, v);
}

/* matching device: construct the two scalar pairs with EE word packs. */
static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* The output is the translation row followed by the transformed point. */
struct MovingPoint {
    u8 pad[0x30];
    Vec origin, point;
    u8 gap[0x50];
    Vec position, direction;
    s32 unknown;
    f32 speed;
    u8 rest[8];
    s32 handle;
    f32 lo, hi, scale;
};

extern "C" {
Vec4 func_00108830(void);
f32 func_001065E0(f32, f32, f32);
void func_0010771C(Matrix *, Vec *, s32);
extern f32 D_00635488;

void func_004539F0(MovingPoint *p)
{
    p->speed = func_001065E0(func_00108830()[0], p->lo, p->hi) * p->scale * D_00635488 * 60.0f;
    Matrix m;
    func_0010771C(&m, &p->position, p->handle);
    Vec t = Pack(0.0f, 0.0f, -20.0f, 1.0f);
    Vec b = Transform(&m, t);
    p->origin = m.row[3];
    p->point = b;
}
}
