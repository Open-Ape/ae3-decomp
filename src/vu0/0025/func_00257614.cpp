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

/* A menu grid: cells hold a sprite handle and a position. */
struct Grid {
    u8 pad0[0x14];
    s32 width, height;
    u8 pad1C[4];
    Vec4 origin;
    u8 motion[0x60];
    f32 speed;
    u8 pad94[0xC];
    Vec4 offset;
    s32 *handles;
    Vec4 *positions;
    /* matching device: returning a reference puts the array base first in the address sum. */
    s32 &at(s32 i) { return handles[i]; }
};

extern "C" {
Point *func_00256F00(Grid *);
s32 func_002570A0(Grid *, s32, s32, u8);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001E7510(s32, Vec4);
void func_0038C44C(void *, f32, f32, f32);
void func_0038C638(void *);
void func_0038C6B4(void *);
}

extern "C" s32 func_00257614(Grid *self, s32 x, s32 y, u8 wrap)
{
    Point p = *func_00256F00(self);
    s32 moved = func_002570A0(self, x, y, wrap);
    if (self->handles) {
        for (s32 row = 0; row < self->height; ++row) {
            for (s32 column = 0; column < self->width; ++column) {
                s32 index = column + row * self->width;
                if ((u8)func_0037052C(self->at(index))) {
                    Vec4 at = self->origin + self->positions[index]; func_001E7510(func_003704E8(self->at(index)), at);
                }
            }
        }
    }
    Vec4 v = self->origin + self->positions[p.x + p.y * self->width] + self->offset; func_0038C44C(self->motion, v[0], v[1], self->speed);
    func_0038C638(self->motion);
    func_0038C6B4(self->motion);
    return moved;
}
