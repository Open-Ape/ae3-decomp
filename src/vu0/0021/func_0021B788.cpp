// Tests in the XZ plane whether a point lies inside a polygon, or at most `margin` outside each edge.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long DoubleWords __attribute__((mode(V2DI)));

struct Header {
    u8 pad0[0x16];
    u16 count;
};

struct Polygon {
    u8 pad0[0x30];
    Header *header;
    u8 pad34[0xC];
    s128 points[1];
};

/* The helpers pass vectors as s128: the extra copies give the register allocation of the original. */

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: take the low word of a quadword as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 sub(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a);
}

static inline f32 dot(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return getX((s128)d);
}

static inline s128 cross(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

static inline s128 withY(s128 v, s32 y)
{
    s128 low;
    /* matching device: interleave the integer y with the low half of the vector. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    DoubleWords high = __builtin_mips5900_pcpyud((DoubleWords)v, (DoubleWords)v);
    return (s128)__builtin_mips5900_pcpyld(high, (DoubleWords)low);
}

static inline s128 upAxis()
{
    /* matching device: name the hardware register that holds (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    /* The two masked operations together write all four lanes: (0, 1, 0, 0). */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return (s128)v;
}

static inline bool below(f32 a, f32 b)
{
    return a < b;
}

extern "C" bool func_0021B788(Polygon *self, s128 point, f32 margin)
{
    s128 current = self->points[self->header->count - 1];
    for (s32 i = 0; i < self->header->count; i++) {
        s128 previous = current;
        s128 up = upAxis();
        current = self->points[i];
        s128 edge = withY(sub(current, previous), 0);
        s128 normal = cross(up, edge);
        f32 limit = dot(normal, previous) - margin;
        if (below(dot(normal, point), limit))
            return false;
    }
    return true;
}
