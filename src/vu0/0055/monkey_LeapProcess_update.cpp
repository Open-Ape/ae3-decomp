// Turns the owner by a random angle, looks for a clear point ahead of it and starts a walk request to that point.
// Later calls poll the request. Returns 1 when a flag blocks the step, 2 when it is over, 0 while it runs.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));

/* Field names are inferred from the projected step and the request poll. */
struct Request { virtual ~Request(); };
struct Holder { Request *task; s32 result; };
struct Model { u8 pad[0x40]; s128 pos; Vec dir; };
struct Stats { u8 pad[0x368]; f32 step; };
struct Owner {
    u8 pad[8];
    Stats *stats;
    u8 padC[8];
    Model *model;
    u8 pad18[0x18];
    void *map;
};
struct Scale { u8 pad[0x64]; f32 x, y; };
struct Action {
    void *vt;
    Owner *owner;
    Holder holder;
    Scale *scale;
    u16 **triangle;
};
union Point { s128 bits; Vec v; };

extern "C" {
extern u8 gameRandom[];
Request *_Znwj(u32);
f32 Puppet_getAngle(Model *);
void Puppet_setAngle(Model *, f32);
/* matching device: the returned pointer is not used here. */
void monkeyBody_findTriangle(Owner *, u16 **);
s128 MonkeyGround_findOnTriangle(void *, s128, u16 **);
/* matching device: the last two arguments are passed as words; the definition reads them as bytes. */
s32 monkeyTask_update(Holder *, s32, s32, s32);
f32 Random_float(void *, f32, f32);
f32 Vector_dot(Vec, Vec);
s128 navTriangle_followLine(void *, s128, s128, u16 ***);
/* matching device: the second and fourth arguments are pointers; the definition takes the same words as integers. */
void monkey_JumpProcess_construct(Request *, Owner *, s128, Scale *, s32);
s32 monkey_LeapProcess_update(Action *, s32);
}

static inline bool isFar(f32 step, f32 distance) { return step < distance; }

s32 monkey_LeapProcess_update(Action *self, s32 flags)
{
    Owner *owner = self->owner;
    if (!self->holder.task && ((flags & 1) == 1 || (u8)((flags >> 1) & 1)))
        return 1;
    Holder *holder = &self->holder;
    if (!holder->task) {
        if (!owner->map)
            return 2;
        f32 step = owner->stats->step * self->scale->x * self->scale->y;
        Model *model = owner->model;
        f32 angle = Puppet_getAngle(model);
        angle += Random_float(gameRandom, -1.03672564f, 1.03672564f);
        Puppet_setAngle(model, angle);

        s128 result[2];
        Point keep;
        Vec to = __builtin_mips5900_vmulf(15, model->dir, step, model->dir);
        /* matching device: load the start straight into the argument register. */
        register s128 start asm("a1") = model->pos;
        void *map = owner->map;
        Vec from = (Vec)start;
        to = __builtin_mips5900_vadd(15, from, to, to);
        keep.v = from;
        /* matching device: keep the start live past the sum, so the sum stays in the register of the direction. */
        __asm__("" : "+j"(to) : "j"(from));
        s128 hit = navTriangle_followLine(map, start, (s128)to, &self->triangle);
        Vec delta = __builtin_mips5900_vsub(15, keep.v, (Vec)hit, keep.v);
        f32 length = __builtin_sqrtf(Vector_dot(delta, delta));
        step *= 0.5f;
        if (!isFar(step, length))
            return 2;

        Point goal;
        goal.bits = MonkeyGround_findOnTriangle(result, hit, self->triangle);
        Request *task = _Znwj(0x80);
        /* matching device: read the projected point back through VU0 after the allocation. */
        register Vec point asm("vf2") = goal.v;
        monkey_JumpProcess_construct(task, owner, (s128)point, self->scale, 0);
        delete self->holder.task;
        self->holder.task = task;
        return 0;
    }
    if (monkeyTask_update(holder, flags, 0, 0)) {
        monkeyBody_findTriangle(owner, self->triangle);
        return 2;
    }
    return 0;
}
