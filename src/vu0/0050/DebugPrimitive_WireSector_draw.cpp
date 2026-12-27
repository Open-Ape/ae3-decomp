/* Draws the outline of a wire sector: an arc of nine points around the y axis with a height of one to both sides. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: only names the unused last operand of the vector builtins. */
register Vec unit asm("vf0");

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline u128 add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, unit); }
static inline u128 sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, unit); }

struct Matrix { u128 x, y, z, w; };

struct WireSector {
    u8 pad00[0x10];
    Matrix transform;
    f32 angle;
    u8 pad54[0xC];
    u128 color;
};

extern "C" {
f32 fastSin(f32); /* sine */
f32 fastCos(f32); /* cosine */
/* matching device: the matrix is declared by value here (its definition takes the same address as a pointer), which
   makes a new stack copy for each call. The fifth argument is the address of the colour. */
u64 *debugDraw_drawLineStrip(u64 *, Matrix, const u128 *, s32, const u128 *, bool);
}

extern "C" u64 *DebugPrimitive_WireSector_draw(WireSector *self, u64 *packet)
{
    u128 arc[9], top[9], bottom[9];
    u128 up = makeVec4(0.0f, 1.0f, 0.0f, 0.0f);
    u128 center = makeVec4(0.0f, 0.0f, 0.0f, 1.0f);
    for (s32 i = 0; i < 9; i++) {
        f32 angle = self->angle * i / 8.0f - self->angle * 0.5f;
        /* matching device: the zero is set before the cosine call. */
        f32 x = fastSin(angle), y = 0.0f;
        u128 point = makeVec4(x, y, fastCos(angle), 1.0f);
        arc[i] = point;
        top[i] = add(point, up);
        bottom[i] = sub(point, up);
    }
    u128 frame[8];
    frame[0] = add(center, up);
    frame[1] = add(arc[0], up);
    frame[2] = sub(arc[0], up);
    frame[3] = sub(center, up);
    frame[4] = sub(arc[8], up);
    frame[5] = add(arc[8], up);
    frame[6] = add(center, up);
    frame[7] = sub(center, up);
    u128 middle[3] = { arc[0], center, arc[8] };
    packet = debugDraw_drawLineStrip(packet, self->transform, frame, 8, &self->color, true);
    packet = debugDraw_drawLineStrip(packet, self->transform, middle, 3, &self->color, false);
    packet = debugDraw_drawLineStrip(packet, self->transform, arc, 9, &self->color, false);
    packet = debugDraw_drawLineStrip(packet, self->transform, top, 9, &self->color, false);
    return debugDraw_drawLineStrip(packet, self->transform, bottom, 9, &self->color, false);
}
