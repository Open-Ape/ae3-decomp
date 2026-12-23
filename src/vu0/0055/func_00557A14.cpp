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
extern u8 D_00698E48[];
Request *_Znwj(u32);
f32 func_00276580(Model *);
void func_00276598(Model *, f32);
/* matching device: the returned pointer is not used here. */
void func_0030FFD0(Owner *, u16 **);
s128 func_00313084(void *, s128, u16 **);
/* matching device: the last two arguments are passed as words; the definition reads them as bytes. */
s32 func_003161B8(Holder *, s32, s32, s32);
f32 func_0036F548(void *, f32, f32);
f32 func_004748AC(Vec, Vec);
s128 func_004C1B3C(void *, s128, s128, u16 ***);
/* matching device: the second and fourth arguments are pointers; the definition takes the same words as integers. */
void func_00556F3C(Request *, Owner *, s128, Scale *, s32);
s32 func_00557A14(Action *, s32);
}

static inline bool isFar(f32 step, f32 distance) { return step < distance; }

s32 func_00557A14(Action *self, s32 flags)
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
        f32 angle = func_00276580(model);
        angle += func_0036F548(D_00698E48, -1.03672564f, 1.03672564f);
        func_00276598(model, angle);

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
        s128 hit = func_004C1B3C(map, start, (s128)to, &self->triangle);
        Vec delta = __builtin_mips5900_vsub(15, keep.v, (Vec)hit, keep.v);
        f32 length = __builtin_sqrtf(func_004748AC(delta, delta));
        step *= 0.5f;
        if (!isFar(step, length))
            return 2;

        Point goal;
        goal.bits = func_00313084(result, hit, self->triangle);
        Request *task = _Znwj(0x80);
        /* matching device: read the projected point back through VU0 after the allocation. */
        register Vec point asm("vf2") = goal.v;
        func_00556F3C(task, owner, (s128)point, self->scale, 0);
        delete self->holder.task;
        self->holder.task = task;
        return 0;
    }
    if (func_003161B8(holder, flags, 0, 0)) {
        func_0030FFD0(owner, self->triangle);
        return 2;
    }
    return 0;
}
