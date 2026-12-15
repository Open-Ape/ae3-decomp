/* Fill a sphere description (centre, radius, far limit) from an object's position and radius. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* The game's lane read (out-of-line copy func_0044BD5C), matching device: qfsrv lane helper (untied sll). */
static inline f32 Lane(v4si v, s32 i)
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Ref {
    v4si *p;
    s32 n;
};

struct Src {
    u8 pad0[0xC];
    f32 radius;
    u8 pad10[0x20];
    v4si pos;
};

struct Sphere {
    f32 x, y, z;
    s32 pad;
    s32 flags;
    f32 radius;
    f32 limit;
    f32 radius2;
};

extern "C" void func_00269F7C(Src *s, Sphere *o);

void func_00269F7C(Src *s, Sphere *o)
{
    v4si pos = s->pos;
    /* element references the source builds and never reads (retail keeps their stack stores) */
    Ref r0 = {&s->pos, 0};
    Ref r1 = {&s->pos, 1};
    Ref r2 = {&s->pos, 2};
    o->flags = 0;
    o->x = Lane(pos, 0);
    o->y = Lane(pos, 1);
    o->z = Lane(pos, 2);
    o->radius = s->radius;
    o->limit = 100000000.0f;
    o->radius2 = s->radius;
}
