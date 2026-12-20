#include "m2c_ee_packed.h"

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
s128 func_0021BF58(Mesh *, s128, s128, f32, Mesh **);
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

extern "C" void func_00186AA8(Walker *self, const s128 *target)
{
    if (!self->mesh)
        return;

    struct {
        s128 pos;
        s32 detail;
        Mesh *other;
        s128 result;
    } query;

    query.pos = *target;
    s32 state = func_001866C0(self, &query.pos, self->query, &query.detail);
    if (state != self->state) {
        self->listener->changed(self, target, &query.pos, state);
        self->state = state;
    }

    if ((u8)func_0021B788(self->mesh, query.pos, 0.0f)) {
        self->position = query.pos;
        return;
    }

    query.result = func_0021BF58(self->mesh, self->position, query.pos, 0.01f, &query.other);
    if (!(u8)func_0021B788(query.other, query.result, 0.0f)) {
        if (!self->listener->move(self, &query.result, &self->position, 1))
            self->position = query.result;
    } else {
        self->mesh = query.other;
        if (self->listener->move(self, target, &query.result, 1))
            self->position = copyHeight(query.result, self->position);
        func_001865F8(self);
    }
}
