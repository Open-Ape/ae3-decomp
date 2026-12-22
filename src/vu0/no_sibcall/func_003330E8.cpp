/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations and -fno-optimize-sibling-calls keeps the last
   call inside the frame. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec make(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack pairs of floats without a stack copy. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec unitZ(f32 z)
{
    Words xy, zw;
    /* matching device: pack pairs of floats without a stack copy. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(0.0f));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    /* matching device: hold the axis in s1 and keep z alive past the packs, so the zero pair is packed first. */
    register Vec v asm("s1") = (Vec)__builtin_mips5900_ppacw(zw, xy);
    asm("" : "+r"(v) : "r"(z));
    return v;
}

static inline Vec unitX()
{
    Vec v;
    v = __builtin_mips5900_vsub(14, unit, unit, v);
    v = __builtin_mips5900_vaddbc(1, unit, unit, 8, v);
    return v;
}

/* Layout and names inferred from the calls: three spheres, a center and two limits. */
struct Body;
struct Owner {
    u8 pad[8];
    Body *body;
};

extern "C" {
void func_003547F0(Body *, Vec, f32);
void func_00354A88(Body *, Vec);
void func_003549FC(Body *, f32);
void func_00354A7C(Body *, f32);
}

extern "C" void func_003330E8(Owner *self)
{
    Body *body = self->body;
    Vec front = unitZ(1.0f);
    Vec up = cross(front, unitX());
    Vec from = scale(front, 10.0f);
    func_003547F0(body, add(from, scale(up, -3.0f)), 3.0f);
    func_003547F0(body, add(from, scale(up, 3.0f)), 4.0f);
    Vec to = scale(front, -3.0f);
    func_003547F0(body, to, 2.0f);
    func_00354A88(body, add(scale(add(from, to), 0.5f), make(-0.7f, 0.0f, 0.0f, 0.0f)));
    func_003549FC(body, 2.5f);
    func_00354A7C(body, 8.0f);
}
