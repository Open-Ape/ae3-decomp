/* Moves a boss effect while its timer runs and removes it afterwards. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "game/entity/boss_Drag.h"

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

/* The part of an object that moves it. */
struct Mover {
    virtual void move(const Rows &, s32);
};

extern "C" {
extern f32 D_00635488;
extern const u128 D_006BA720;
void func_00441F40(Rows *);
void Entity_kill(boss_Drag *);
Entity *func_0020B468(boss_DragTarget *);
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

static inline void move(boss_DragTarget *target, const Rows &m)
{
    Entity *object = func_0020B468(target);
    Mover *mover = (Mover *)object->query(D_006BA720);
    mover->move(m, 1);
}

extern "C" void boss_Drag_interact(boss_Drag *self)
{
    f32 dt = D_00635488;
    if (self->time > 0.0f) {
        self->time -= dt;
        if (self->time < 0.0f) {
            Entity_kill(self);
            return;
        }
    } else if (self->time != 0.0f) {
        Entity_kill(self);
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
        u128 goal = *(u128 *)&self->destination;
        boss_DragTarget *target = &self->target;
        Entity *body = func_0020B468(target);
        /* the last operand only fills the unused lanes; all four are written */
        Vec delta;
        delta = __builtin_mips5900_vsub(15, (Vec)goal, body->position, delta);
        move(target, Translate(delta));
        Entity_kill(self);
        break;
    }
    }
}
