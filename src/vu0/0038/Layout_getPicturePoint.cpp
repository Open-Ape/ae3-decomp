/* Returns an anchor point of one group element: its position, or the position plus one of three offsets. */
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 for the point arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

/* The empty constructors keep the first-use guards of the static points. */
struct Point {
    Vec v;
    Point() {}
};
struct Corner {
    s128 q;
    Corner() {}
};

/* Layout inferred from the position and the three offset pairs. */
struct Sprite {
    u8 pad[0x10];
    f32 x, y;
    f32 offset1X, offset1Y;
    f32 offset2X, offset2Y;
    f32 offset3X, offset3Y;
};
struct Group;

extern "C" Sprite *Layout_getSprite(Group *, s32);

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec vec2(f32 x, f32 y) { return (Vec)m2c_ee_vec4_bits(x, y, 0.0f, 0.0f); }

static inline Vec lerp(Vec a, Vec b, f32 t)
{
    Vec d = __builtin_mips5900_vsub(15, b, a, b);
    d = __builtin_mips5900_vmulf(15, d, t, d);
    return __builtin_mips5900_vadd(15, a, d, a);
}

/* matching device: give the guard bytes of the static points their address names. */
asm("D_00745EF8 = _ZGVZ22Layout_getPicturePointE6result");
asm("D_00745F00 = _ZGVZ22Layout_getPicturePointE4edge");

extern "C" s128 Layout_getPicturePoint(Group *group, s32 index, s32 anchor)
{
    /* matching device: the labels give the static points their address names. */
    static Point result asm("D_00745F10");
    static Corner edge[2] asm("D_00745F20");
    Sprite *s = Layout_getSprite(group, index);
    switch (anchor) {
    case 1:
        result.v = add(vec2(s->x, s->y), vec2(s->offset1X, s->offset1Y));
        break;
    case 0:
    default:
        result.v = vec2(s->x, s->y);
        break;
    case 2:
        result.v = add(vec2(s->x, s->y), vec2(s->offset2X, s->offset2Y));
        break;
    case 3:
        result.v = add(vec2(s->x, s->y), vec2(s->offset3X, s->offset3Y));
        break;
    case 4: {
        Vec from = vec2(s->x, s->y);
        edge[0].q = (s128)from;
        Vec to = add(from, vec2(s->offset3X, s->offset3Y));
        /* matching device: pointer arithmetic keeps a separate address for the second corner. */
        (edge + 1)->q = (s128)to;
        result.v = lerp(from, to, 0.5f);
        break;
    }
    }
    return (s128)result.v;
}
