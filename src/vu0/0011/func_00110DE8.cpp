/* Moves a boss effect while its timer runs and removes it afterwards. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register Vec unit asm("vf0");

struct Rows {
    Pair x, y, z;
    Vec w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Component;
struct ComponentMethods {
    void (*move)(Component *, const Rows &, s32);
    void *unk4;
    Component *(*find)(Component *, u128);
};
struct Component {
    ComponentMethods *methods;
    u8 pad[0x2C];
    Vec position;
};
struct Handle { Component *object; s32 generation; };

/* Field names are inferred from the two movement modes. */
struct Mover {
    u8 pad[0x58];
    Handle target;
    s32 mode;
    f32 time;
    u8 pad68[8];
    Vec velocity;
    u128 destination;
};

extern "C" {
extern f32 D_00635488;
extern const u128 D_006BA720;
void func_00441F40(Rows *);
void func_0020AF68(Mover *);
Component *func_0020B468(Handle *);
}

static inline Rows Translate(Vec t)
{
    Rows m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (Pair)r0;
    m.y = r1;
    m.z = (Pair)r2;
    return Rows(m);
}

static inline void move(Handle *target, const Rows &m)
{
    Component *object = func_0020B468(target);
    Component *body = object->methods->find(object, D_006BA720);
    body->methods->move(body, m, 1);
}

extern "C" void func_00110DE8(Mover *self)
{
    f32 dt = D_00635488;
    if (self->time > 0.0f) {
        self->time -= dt;
        if (self->time < 0.0f) {
            func_0020AF68(self);
            return;
        }
    } else if (self->time != 0.0f) {
        func_0020AF68(self);
        return;
    }
    switch (self->mode) {
    case 0: {
        Vec drag = __builtin_mips5900_vmulf(15, self->velocity, 1.0f / self->time, self->velocity);
        drag = __builtin_mips5900_vmulf(15, drag, dt, drag);
        self->velocity = __builtin_mips5900_vsub(15, self->velocity, drag, self->velocity);
        Vec step = __builtin_mips5900_vmulf(15, self->velocity, D_00635488, self->velocity);
        const Rows &m = Translate(step);
        move(&self->target, m);
        break;
    }
    case 2: {
        /* matching device: read the destination as a packed integer so it stays in a general register. */
        u128 goal = self->destination;
        Handle *target = &self->target;
        Component *body = func_0020B468(target);
        /* the last operand only fills the unused lanes; all four are written */
        Vec delta;
        delta = __builtin_mips5900_vsub(15, (Vec)goal, body->position, delta);
        move(target, Translate(delta));
        func_0020AF68(self);
        break;
    }
    }
}
