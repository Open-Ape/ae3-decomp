/* matching device: -mvu0-use-vf1-vf31 enables the distance calculation.
 * -fno-sched-interblock keeps the event arguments inside their branches. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* The owner has a path and a saved copy of the task time. */
struct Path { u8 pad[4]; bool done; };
struct Owner { u8 pad[0x14]; Path *path; u8 pad18[0x28]; f32 time; };
struct Task { u8 pad[0x14]; Owner *owner; u8 pad18[0x28]; f32 time; Vec point; };
struct Name { s128 lo, hi; };
struct Event { const char *vt; u8 pad[0x3C]; };
struct Timed : Event { f32 timer; u8 pad44[12]; };

extern "C" {
extern const char D_0071A2B0[], D_0071A130[], D_006B5CB8[], D_006B5AC0[];
void func_0037A738(f32 *, f32);
f32 func_0037FE68(Path *);
void func_0037A75C(f32 *, f32, f32);
void func_0037FAF0(Path *, f32);
Vec *func_0037FEF8(Path *);
void func_0037A6DC(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_0035AB88(Name *, const char *);
void func_00378100(Event *, const Name &);
void func_003781D0(Task *, Event *);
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

extern "C" void func_005EF0B8(Task *self)
{
    Name name;
    f32 copy;
    f32 zero = 0.0f;
    func_0037A738(&self->time, 1.0f);
    func_0037A75C(&self->time, zero, func_0037FE68(self->owner->path));
    func_0037FAF0(self->owner->path, self->time);
    Vec pos = *func_0037FEF8(self->owner->path);
    Vec delta = __builtin_mips5900_vsub(15, self->point, pos, self->point);
    if (__builtin_fabsf(length(delta) - 6.5f) < 0.3f) {
        Owner *owner = self->owner;
        func_0037A6DC(&copy, func_0037A6E4(&self->time));
        owner->time = copy;
        f32 t = func_0037A6E4(&self->time);
        if (__builtin_fabsf(t - func_0037FE68(self->owner->path)) < 0.1f) {
            self->owner->path->done = true;
            Event *event = (Event *)::operator new(sizeof(Event));
            func_0035AB88(&name, D_0071A2B0);
            func_00378100(event, name);
            event->vt = D_006B5CB8;
            func_003781D0(self, event);
        } else {
            Timed *event = (Timed *)::operator new(sizeof(Timed));
            func_0035AB88(&name, D_0071A130);
            func_00378100(event, name);
            event->vt = D_006B5AC0;
            func_0037A6DC(&event->timer, zero);
            func_003781D0(self, event);
        }
    }
}
