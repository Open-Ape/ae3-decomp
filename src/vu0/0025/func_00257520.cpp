#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Vec4;

/* A lane of a vector, read when it is converted to a float. */
struct ElemRef {
    Vec4 *p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

/* The quadword is typed as an integer: vector loads then do not alias the stores of the lane references. */
struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the three nops before the EE lane selection. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline Vec4 operator+(Vec4 a, Vec4 b)
{
    Vec4 r;
    r.q = (u128)__builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, (v4sf)a.q);
    return r;
}

struct Point {
    s32 x, y;
};

/* A menu grid: the selected cell moves the cursor to that cell's position. */
struct Grid {
    u8 pad0[0x14];
    s32 width;
    u8 pad18[8];
    Vec4 origin;
    u8 motion[0x70];
    Vec4 offset;
    u8 padB0[4];
    Vec4 *positions;
};

extern "C" {
Point *func_00256F00(Grid *);
void func_0038C44C(void *, f32, f32, f32);
void func_0038C638(void *);
}

extern "C" void func_00257520(Grid *self)
{
    if (self->positions) {
        Point p = *func_00256F00(self);
        Vec4 v = self->origin + self->positions[p.x + p.y * self->width] + self->offset;
        func_0038C44C(self->motion, v[0], v[1], 1.0f);
        func_0038C638(self->motion);
    }
}
