#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins and -fno-optimize-sibling-calls
   keeps the last call before the epilogue. */
extern "C" void func_0035AB88(struct Name *, const char *);

namespace {
/* Layout inferred from the motion track, name and effect calls. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x70];
    f32 start, duration;
    f32 (*curve)(f32);
    f32 pad16C, current, initial, end;
    u8 pad17C[0x210 - 0x17C];
    s128 velocity;
    u8 pad220[0x2C];
    f32 height;
    u8 pad250[0x98];
    u8 controller[0x5C];
    f32 surface;
    u8 pad348[0x460 - 0x348];
    f32 scale;
    u8 pad464[0x28];
    s32 flags;
    u8 pad490[0x540 - 0x490];
    Vec position;
    u8 pad550[0x840 - 0x550];
    s32 mode;
    u8 pad844[0x74];
    s32 count;
};
struct State { void (*handler)(); s32 adjustment; };
/* Returned in memory because of its copy constructor. */
struct Handle {
    u8 data[4];
    Handle() {}
    Handle(const Handle &other) { *this = other; }
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[12];
    State next;
    u8 pad38[6];
    u8 still;
    u8 pad3F[5];
    s32 stroke;
    u8 pad48[12];
    f32 blend;
    u8 pad58[0x60];
    s32 clip;
    Handle ripple;
};
struct Clip { s128 data[3]; };
struct Motion;

/* matching device: compute the minimum of two constants at run time. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
}

struct Name {
    s128 key[2];
    Name(const char *text) { func_0035AB88(this, text); }
};

extern "C" {
extern const State D_0070F728;
extern const char D_0070F730[], D_0070F740[];
void func_00332428(void *, s32);
f32 func_003317FC(f32);
f32 func_00345160(Actor *);
s32 func_00350FA8(Clip *, const char *);
Motion *func_00344DA0(Actor *);
void *func_0031AF8C(Motion *, Clip *, s32, f32);
void func_005A237C(Action *);
s32 func_001651E4(Handle *);
s128 func_0047DACC(s128, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
Handle func_00165518(const Name &, s128, s128);
void func_005A3260(Action *, u8);
s32 func_00351218(Action *);

/* Starts the ripple at the water surface, ahead of the actor and led by its velocity. */
static inline Handle StartRipple(Action *self, const Name &name)
{
    Actor *actor = self->actor;
    Vec ahead = __builtin_mips5900_vmulf(15, actor->facing, 2.0f, actor->facing);
    Vec point = __builtin_mips5900_vadd(15, actor->position, ahead, ahead);
    f32 height = actor->height;
    Vec drift = (Vec)func_0047DACC(actor->velocity, height);
    drift = __builtin_mips5900_vmulf(15, drift, actor->scale, drift);
    drift = __builtin_mips5900_vmulf(15, drift, 4.0f, drift);
    point = __builtin_mips5900_vadd(15, point, drift, point);
    s128 position = func_0047DACC((s128)point, actor->surface);
    return func_00165518(name, position, func_0044BD3C(2.0f, 2.0f, 2.0f, 0.0f));
}

void func_005A153C(Action *self)
{
    Clip clip;
    Actor *actor = self->actor;
    actor->flags = 0x1870;
    actor->mode = 11;
    actor->count = 1;
    func_00332428(actor->controller, 0);
    self->blend = 0.0f;
    f32 end = self->blend;
    f32 initial = actor->current;
    actor->curve = func_003317FC;
    actor->initial = initial;
    actor->end = end;
    actor->duration = 0.3f;
    actor->start = Min(end, 0.3f);
    self->still = func_00345160(actor) == end;
    if (self->clip == 0) {
        func_00350FA8(&clip, D_0070F730);
        func_0031AF8C(func_00344DA0(actor), &clip, 0, 0.5f);
    } else {
        func_005A237C(self);
    }
    if (!func_001651E4(&self->ripple))
        self->ripple = StartRipple(self, D_0070F740);
    self->stroke = 0;
    func_005A3260(self, 0);
    __builtin_memcpy(&self->next, &D_0070F728, sizeof(State));
    func_00351218(self);
}
}
