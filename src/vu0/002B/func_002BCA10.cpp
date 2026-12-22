/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

/* Places a camera segment behind the actor: it starts 40 units back and 10 up, or 20 back and 2 up while flag
   0x4000000 is set, and ends at the actor. func_002BB814 then moves the start out of the scenery. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;

    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack each pair of scalar components in a general register. */
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

struct Segment {
    u8 pad0[0x20];
    Vec4 start, end;
    u8 pad40[0x38];
    s32 mode;
};

struct Actor {
    u8 pad0[0x210];
    Vec4 position, direction;
    u8 pad230[0x4C4];
    u32 flags;
};

extern "C" {
/* matching device: the definition returns the segment address as s32. */
Segment *func_002BD32C(s32);
s32 func_002BB814(Segment *, s32);

void func_002BCA10(Actor *self, s32 index)
{
    Segment *segment = func_002BD32C(index);
    segment->mode = 1;
    f32 distance = -40.0f;
    if (self->flags & 0x4000000) {
        distance = -20.0f;
        segment->mode = 8;
        segment->start = self->position + self->direction * distance + Vec4(0, 2, 0, 0);
    } else {
        segment->start = self->position + self->direction * distance + Vec4(0, 10, 0, 0);
    }
    segment->end = self->position;
    func_002BB814(segment, 0);
}
}
