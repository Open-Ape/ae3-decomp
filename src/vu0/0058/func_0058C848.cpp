#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Offsets inferred from the two actors, playback nodes and interpolation track. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0x210];
    s128 velocity;
    u8 pad220[0x2C];
    f32 height;
    u8 pad250[0x98];
    u8 controller[0xE8];
    u8 sound[0x90];
    f32 scale;
    u8 pad464[0x28];
    s32 flags;
    u8 pad490[0x1F0];
    Vec target;
    u8 pad690[0x1B0];
    s32 mode;
    u8 pad844[0x74];
    s32 count;
    f32 rate, duration;
};
struct Parts { u8 pad[8]; void *target; };
struct Model {
    u8 pad[4];
    Parts *parts;
    u8 gap[0x68];
    f32 time, duration;
    f32 (*curve)(f32);
    f32 current, start, end, elapsed;
};
struct Owner { u8 pad[4]; Actor *actor; u8 gap[0x2C]; Model *model; };
struct State { s32 (*handler)(); s32 adjustment; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[8];
    Owner *owner;
    State next;
    Vec direction;
    s32 pad50, frame, kind;
};
struct Clip { s128 data[3]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; u8 gap[4]; void *motion; };
struct Handle { u8 pad[8]; Node *node; };

/* matching device: VU0 uses vf0.w for reciprocal length and pextlw to clear Y. */
register Vec unit asm("vf0");
static inline Vec horizontal(s128 v)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    Vec d = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
    Vec dot = __builtin_mips5900_vmul(15, d, d, d);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dot, 1));
    return __builtin_mips5900_vmulf(15, d, inv, d);
}
}

extern "C" {
extern const State D_0070BA90;
extern const char D_0070BA98[], D_0070BAA0[], D_0070BAA8[], D_0070BAB8[];
extern const char D_0070BAD0[], D_0070BAF0[], D_0070BB08[];
void func_00332428(void *, s32);
Handle *func_00344D90(Actor *);
s32 func_00351498(s32, s32, s32);
s32 func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
Vec *func_00344E88(Actor *);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00468E24(Vec *, s128);
s128 func_0047DACC(s128, f32);
s128 func_0044C3C8(s128, f32);
s32 func_003460EC(Actor *, Vec);
void func_00349B50(void *, const char *);
void func_003494F4(void *, s128, s128);
f32 func_0057F64C(f32);
void func_003452F8(Actor *, Vec, f32 (*)(f32), f32, f32);
s32 func_00350970();
f32 func_003317FC(f32);
s32 func_00246370();
void func_002464B0(void *, s32, f32, f32);
void func_00344FF8(Actor *, s32);
s32 func_00351218(Action *);

s32 func_0058C848(Action *self)
{
    Actor *actor = self->actor;
    actor->flags = 0x4040;
    actor->mode = 19;
    func_00332428(actor->controller, 8);
    self->frame = 0;
    void *motion = func_00344D90(actor)->node->motion;
    if (!func_00351498((s32)motion, 9, (s32)D_0070BA98) &&
        !func_00351498((s32)motion, 15, (s32)D_0070BAA0)) {
        Clip clip;
        func_00350FA8(&clip, D_0070BAA8);
        func_0031AF8C(func_00344DA0(actor), &clip, 0, 1.0f)->part->enabled = 1;
    }
    Actor *other = self->owner->actor;
    Vec *matrix = func_00344E88(other);
    Vec point = (Vec)func_00468E24(matrix, func_0044BD3C(2.5f, 13.0f, 8.0f, 1.0f));
    f32 height = other->height;
    Vec v = (Vec)func_0047DACC(other->velocity, height);
    v = __builtin_mips5900_vmulf(15, v, other->scale, v);
    point = __builtin_mips5900_vadd(15, point, v, point);
    Vec target = __builtin_mips5900_vmulf(15, other->target, 0.5f, other->target);
    point = __builtin_mips5900_vmulf(15, point, 0.5f, point);
    point = __builtin_mips5900_vadd(15, point, target, point);
    s128 origin = func_0044C3C8((s128)point, 1.0f);
    Vec offset = __builtin_mips5900_vmulf(15, self->direction, -800.0f, self->direction);
    func_003460EC(actor, __builtin_mips5900_vadd(15, (Vec)origin, offset, offset));
    actor->count = 3;
    actor->duration = 3.0f;
    actor->rate = 0.35f;
    const char *sound;
    if (self->kind == 1) {
        func_00349B50(actor->sound, D_0070BAB8);
        sound = D_0070BAD0;
    } else {
        func_003494F4(actor->sound, origin, (s128)self->direction);
        func_003452F8(actor, horizontal((s128)self->direction), func_0057F64C, 5.0f, 0.4f);
        if (!func_00350970())
            sound = D_0070BB08;
        else
            sound = D_0070BAF0;
    }
    func_00349B50(actor->sound, sound);
    Model *model = self->owner->model;
    if (model) {
        f32 zero = 0.0f, duration = 1.0f, start;
        /* matching device: retain both time stores and compute the minimum at run time. */
        *(volatile f32 *)&model->time = zero;
        asm("min.s %0,%1,%2" : "=f"(start) : "f"(zero), "f"(duration));
        model->current = 1.8f;
        model->start = 1.8f;
        model->time = start;
        model->curve = func_003317FC;
        model->end = duration;
        model->duration = duration;
        void *target = model->parts->target;
        func_002464B0(target, func_00246370(), 1.0f, 1.0f);
        model->elapsed = 0.0f;
    }
    func_00344FF8(actor, 0);
    s32 (*handler)() = D_0070BA90.handler;
    s32 adjustment = D_0070BA90.adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    return func_00351218(self);
}
}
