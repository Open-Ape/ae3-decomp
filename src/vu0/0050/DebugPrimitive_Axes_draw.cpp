/* Draws the three axes of a transform, in red, green and blue or all in one colour. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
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

struct Matrix { u128 x, y, z, w; };

struct Axes {
    u8 pad00[0x10];
    Matrix transform;
    u128 color;
    bool colored;
};

extern "C" {
extern const u128 D_0073EC70[6];
/* matching device: the matrix is declared by value, which makes a new stack copy for each call. */
u64 *debugDraw_drawLinePairs(u64 *, Matrix, const u128 *, s32, const u128 *);
}

extern "C" u64 *DebugPrimitive_Axes_draw(Axes *self, u64 *packet)
{
    if (!self->colored) {
        packet = debugDraw_drawLinePairs(packet, self->transform, D_0073EC70, 6, &self->color);
    } else {
        u128 colors[3];
        colors[0] = makeVec4(1.0f, 0.0f, 0.0f, 1.0f);
        colors[1] = makeVec4(0.0f, 1.0f, 0.0f, 1.0f);
        colors[2] = makeVec4(0.0f, 0.0f, 1.0f, 1.0f);
        packet = debugDraw_drawLinePairs(packet, self->transform, &D_0073EC70[0], 2, &colors[0]);
        packet = debugDraw_drawLinePairs(packet, self->transform, &D_0073EC70[2], 2, &colors[1]);
        return debugDraw_drawLinePairs(packet, self->transform, &D_0073EC70[4], 2, &colors[2]);
    }
    return packet;
}
