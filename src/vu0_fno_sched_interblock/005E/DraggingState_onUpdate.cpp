/* matching device: -mvu0-use-vf1-vf31 enables the distance calculation.
 * -fno-sched-interblock keeps the event arguments inside their branches. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* The owner has a path and a saved copy of the task time. */
struct Path { u8 pad[4]; bool done; };
struct Owner { u8 pad[0x14]; Path *path; u8 pad18[0x28]; f32 time; };
struct DraggingState { u8 pad[0x14]; Owner *owner; u8 pad18[0x28]; f32 time; Vec point; };
struct Name { s128 lo, hi; };
struct EntityState { const char *vt; u8 pad[0x3C]; };
struct Timed : EntityState { f32 timer; u8 pad44[12]; };

extern "C" {
extern const char D_0071A2B0[], D_0071A130[], EndState_vtable[], IdleState_006B5AC0_vtable[];
void Timer_advance(f32 *, f32);
f32 func_0037FE68(Path *);
f32 Timer_clamp(f32 *, f32, f32);
void func_0037FAF0(Path *, f32);
Vec *func_0037FEF8(Path *);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, const Name &);
void func_003781D0(DraggingState *, EntityState *);
}

/* matching device: move the low word of the VU sum to the scalar unit. */
static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 square;
    __asm__("sll %0,%1,0" : "=r"(square) : "r"(d));
    return __builtin_sqrtf(square);
}

extern "C" void DraggingState_onUpdate(DraggingState *self)
{
    Name name;
    f32 copy;
    f32 zero = 0.0f;
    Timer_advance(&self->time, 1.0f);
    Timer_clamp(&self->time, zero, func_0037FE68(self->owner->path));
    func_0037FAF0(self->owner->path, self->time);
    Vec pos = *func_0037FEF8(self->owner->path);
    Vec delta = __builtin_mips5900_vsub(15, self->point, pos, self->point);
    if (__builtin_fabsf(length(delta) - 6.5f) < 0.3f) {
        Owner *owner = self->owner;
        Timer_set(&copy, Timer_get(&self->time));
        owner->time = copy;
        f32 t = Timer_get(&self->time);
        if (__builtin_fabsf(t - func_0037FE68(self->owner->path)) < 0.1f) {
            self->owner->path->done = true;
            EntityState *event = (EntityState *)::operator new(sizeof(EntityState));
            Octaword_fromText(&name, D_0071A2B0);
            EntityState_construct_base(event, name);
            event->vt = EndState_vtable;
            func_003781D0(self, event);
        } else {
            Timed *event = (Timed *)::operator new(sizeof(Timed));
            Octaword_fromText(&name, D_0071A130);
            EntityState_construct_base(event, name);
            event->vt = IdleState_006B5AC0_vtable;
            Timer_set(&event->timer, zero);
            func_003781D0(self, event);
        }
    }
}
