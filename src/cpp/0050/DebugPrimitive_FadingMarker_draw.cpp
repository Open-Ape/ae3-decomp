#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

struct Vec4 {
    u128 q;
};

/* One lane of a vector in memory. */
struct Lane {
    Vec4 *p;
    s32 index;
    Lane(s32 i, Vec4 *v) : p(v), index(i) {}
    operator f32() const
    {
        u128 lane;
        /* matching device: preserve the idle slots and extract a lane with the EE shift register. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
            : "=r"(lane) : "r"(index * 4), "r"(p->q));
        f32 value;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(value) : "r"(lane));
        return value;
    }
};

/* matching device: naming the index before the vector sets the order of the two registers. */
static inline Lane lane(s32 i, Vec4 &v) { return Lane(i, &v); }

extern "C" u128 simd_Vector_with(u128, s32, f32); /* returns the vector with one lane replaced */

/* matching device: pass the lane by reference to preserve the temporary pair. */
static inline void Set(const Lane &ref, f32 v) { ref.p->q = simd_Vector_with(ref.p->q, ref.index, v); }

struct Matrix {
    u128 a, b, c, d;
    Matrix() {}
    Matrix(const Matrix &m) : a(m.a), b(m.b), c(m.c), d(m.d) {}
};

struct Object {
    u8 pad[0x10];
    u128 pos;
    f32 scale;
    Vec4 color;
    f32 fade;
};
extern "C" {
extern f32 game_pictureTime;
extern s32 D_00649300;
extern u8 D_0073C730[];
void Matrix_construct(Matrix *);
u128 debugDraw_passColor(u128);
void debugDraw_fillColors(u128 *, u128, s32);
/* matching device: the matched definition takes seven words. The matrix is passed by value as the address
   of a copy. */
void *debugDraw_drawTriangleStrip(void *, s32, Matrix, s32, s32, u128 *, void *);

/* Fades the object by half a frame step and, while it is visible, adds its scaled shape with one
   colour for all eight corners to the packet. Names are inferred. */
void *DebugPrimitive_FadingMarker_draw(Object *self, void *packet)
{
    self->fade -= game_pictureTime * 0.5f;
    if (self->fade < 0.0f)
        return packet;
    Matrix m;
    Matrix_construct(&m);
    m.a = makeVec4(self->scale, 0.0f, 0.0f, 0.0f);
    m.b = makeVec4(0.0f, self->scale, 0.0f, 0.0f);
    m.c = makeVec4(0.0f, 0.0f, self->scale, 0.0f);
    m.d = self->pos;
    Vec4 color = self->color;
    Set(lane(3, color), lane(3, color) * self->fade);
    u128 buf[8];
    debugDraw_fillColors(buf, debugDraw_passColor(color.q), 8);
    return debugDraw_drawTriangleStrip(packet, D_00649300, m, 8, 0, buf, D_0073C730);
}
}
