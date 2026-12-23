#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the two reaction states and their motion updates. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x17C - 0xF0];
    f32 start, duration;
    f32 (*curve)(f32);
    f32 pad188, current, initial, turn;
    u8 pad198[0x210 - 0x198];
    s128 velocity;
    u8 pad220[0x20];
    f32 dx, dy, pad248, height, height1, height2;
    s128 offset;
    u8 pad270[0x3D0 - 0x270];
    u8 sound[0x90];
    f32 scale;
    u8 pad464[0x48C - 0x464];
    s32 flags;
    u8 pad490[0x30];
    s128 position;
    u8 pad4D0[0x84C - 0x4D0];
    s32 active;
};
struct State { s32 (*handler)(); s32 adjustment; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[12];
    State next;
    s32 frames;
    u8 turn, fast;
    u8 pad3E[0x60 - 0x3E];
    Vec direction;
    u8 handle[4];
};
struct Name { s128 key[2]; };
struct Clip { Name name; s128 params; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Random;

/* matching device: use VU0 registers for vector arithmetic and insert Y with pextlw. */
static inline Vec setY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}
}

extern "C" {
extern const State D_0070AB58;
extern const char D_0070AAC0[], D_0070A9F0[];
extern f32 D_00635484;
extern Random D_00698E48;
s32 func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
void func_0034528C(Actor *, f32);
f32 func_0057F64C(f32);
void func_003452F8(Actor *, Vec, f32 (*)(f32), f32, f32);
f32 func_0036F548(Random *, f32, f32);
void func_003482C0(void *, void *, s32, const char *, f32);
void func_00349B50(void *, const char *);
s32 func_00351218(Action *);
struct Handle { u16 id, generation; };
struct Effect { s32 duration, frame; s128 *position; };
extern const char D_0070AB60[], D_0070AB70[];
f32 func_00345160(Actor *);
Name Octaword_fromText(const char *);
void *func_00165494(void *, s128 *, s128, s128, Vec);
Effect *func_0016533C(Handle *);

/* matching device: vf0 supplies the zero vector and the unit W lane. */
register Vec unit asm("vf0");

s32 func_00586D70(Action *self)
{
    Actor *actor = self->actor;
#ifdef VERSION_SCPS_15096
    s32 *frames = &self->frames;
    u8 fast = self->fast;
    actor->flags = 0x10C0;
    /* matching device: finish the statements above before the delay is chosen. */
    asm volatile("");
#else
    actor->flags = 0x10C0;
    if (actor->active == 1)
        actor->active = 0;
    /* matching device: -fno-cse-skip-blocks retains the address of the timer across the delay selection. */
    s32 *frames = &self->frames;
    u8 fast = self->fast;
#endif
    f32 delay = 0.3f;
    if (!fast)
        delay = 0.1f;
    /* matching device: mask the cached byte before loading the frame scale. */
    asm("andi %0,%0,0xff" : "+r"(fast) : "m"(D_00635484) : "memory");
    *frames = (s32)(delay * D_00635484);
    if (!fast) {
        f32 speed = func_00345160(actor) * 35.0f;
        Vec v = setY(actor->velocity, actor->height);
        Vec dir = __builtin_mips5900_vmulf(15, v, actor->scale, v);
        func_003452F8(actor, dir, func_0057F64C, speed, 0.5f);
    }
    func_0034528C(actor, 7.8539805f);
    Clip clip;
    func_00350FA8(&clip, D_0070AB60);
    func_0031AF8C(func_00344DA0(actor), &clip, 2, 1.5f)->part->enabled = 1;
    void *sound = self->actor->sound;
    func_003482C0(sound, self->handle, 8, D_0070AAC0, 1.0f);
    func_00349B50(sound, D_0070A9F0);

    Vec v = setY(actor->velocity, actor->height);
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    v = __builtin_mips5900_vsub(15, zero, v, v);
    v = setY((s128)v, 80.0f);
    v = __builtin_mips5900_vmulf(15, v, actor->scale, v);
    Vec dot = __builtin_mips5900_vmul(15, v, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dot, 1));
    Vec direction = __builtin_mips5900_vmulf(15, v, inv, v);
    f32 scale = func_0036F548(&D_00698E48, 0.75f, 1.1f);
    Handle handle;
    s128 *position = &actor->position;
    Name name = Octaword_fromText(D_0070AB70);
    Vec size = (Vec)m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f);
    size = __builtin_mips5900_vmulf(15, size, scale, size);
    func_00165494(&handle, name.key, *position, (s128)size, direction);
    Effect *effect = func_0016533C(&handle);
    effect->duration = -1;
    effect->frame = 0;
    func_0016533C(&handle)->position = position;
    s32 (*handler)() = D_0070AB58.handler;
    s32 adjustment = D_0070AB58.adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    return func_00351218(self);
}
}
