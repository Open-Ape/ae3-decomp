/* matching device: -mvu0-use-vf1-vf31 for the horizontal distance and search direction. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Inferred from the mesh changes and two callback slots. */
struct Mesh;
struct Walker;
struct Listener {
    virtual s32 changed(Walker *, const s128 *, s128 *, s32);
    virtual s32 move(Walker *, const s128 *, s128 *, s32);
};

struct Walker {
    s128 position;
    u8 query[0x130];
    Mesh *mesh;
    u8 pad[4];
    s32 state;
    Listener *listener;
};

extern "C" {
s32 func_001866C0(Walker *, s128 *, void *, s32 *);
s32 func_0021B788(Mesh *, s128, f32);
s128 func_0021BEA8(Mesh *, s128, s128, Mesh **, bool *);
Vec func_00359D80();
void func_001865F8(Walker *);
}

static inline s128 copyHeight(s128 point, s128 source)
{
    f32 y;
    /* matching device: read Y from the rotated low word. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(source)));
    s128 xy;
    /* matching device: preserve X and the upper pair of the new point. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(point));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(point, point), xy);
}

static inline f32 lengthSquared(Vec v)
{
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 x;
    /* matching device: extract the low word of the packed sum. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(sum));
    return x;
}

extern "C" s128 func_00186868(Walker *self, const s128 *target)
{
    if (!self->mesh)
        return *target;
    Mesh *other;
    s32 detail;
    s128 pos = *target;
    s128 *p = &pos;
    s32 state = func_001866C0(self, p, self->query, &detail);
    if (state != self->state) {
        self->listener->changed(self, p, p, state);
        self->state = state;
    }
    if ((u8)func_0021B788(self->mesh, pos, 0.0f))
        return self->position = pos;
    other = 0;
    s128 center = pos;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)center, (Vec)self->position, (Vec)center);
    s128 bits = (s128)delta;
    s128 xy;
    /* matching device: clear Y while preserving X and the upper pair. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(bits));
    Vec flat = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(bits, bits), xy);
    f32 radius = __builtin_sqrtf(lengthSquared(flat)) * 0.5f;
    for (s32 i = 0; i < 100; ++i) {
        other = 0;
        bool retry = false;
        pos = func_0021BEA8(self->mesh, self->position, pos, &other, &retry);
        if (!retry)
            break;
        Vec dir = func_00359D80();
        /* matching device: load the center in vf3 before the radius update. */
        register Vec base asm("vf3") = (Vec)center;
        f32 r = radius;
        radius *= 1.01f;
        Vec offset = __builtin_mips5900_vmulf(15, dir, r, dir);
        /* matching device: retain the scaled offset as the destination of the vector sum. */
        offset = __builtin_mips5900_vadd(15, base, offset, offset);
        asm("" : "+j"(offset));
        pos = (s128)offset;
    }
    if (!other || !(u8)func_0021B788(other, pos, 0.0f)) {
        self->listener->changed(self, p, p, state);
        return self->position = copyHeight(self->position, *target);
    }
    pos = copyHeight(pos, *target);
    self->position = pos;
    self->mesh = other;
    func_001865F8(self);
    return pos;
}
