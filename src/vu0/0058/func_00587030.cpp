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
    s32 dx, dy; f32 pad248, height, height1, height2;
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
    bool turn, fast;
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
extern const char D_0070ABA0[];
f32 func_003317FC(f32);

s32 func_00587030(Action *self)
{
    Actor *actor = self->actor;
    actor->flags = 0x1060;
    s32 *frames = &self->frames;
    /* matching device: form the frame pointer before selecting the delay. */
    asm("" : "+r"(frames));
    bool fast = self->fast;
    f32 delay = 0.3f;
    if (!fast)
        delay = 0.15f;
    *frames = (s32)(delay * D_00635484);
    Clip clip;
    func_00350FA8(&clip, D_0070ABA0);
    func_0031AF8C(func_00344DA0(actor), &clip, 30, 1.0f);
    func_0034528C(actor, 10.471973f);
    if (self->turn) {
        Vec a = actor->facing, b = self->direction;
        Vec cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
        f32 y;
        /* matching device: extract the signed low word after rotating Y into place. */
        asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w((s128)cross)));
        f32 turn = y * 1.5707961f;
        f32 time = func_0036F548(&D_00698E48, 0.3f, 0.8f);
        f32 start;
        /* matching device: preserve operand order and issue the minimum before the track load. */
        asm("min.s %0,%1,%2" : "=f"(start) : "f"(0.0f), "f"(time));
        f32 initial = actor->current;
        actor->curve = func_003317FC;
        actor->turn = turn;
        actor->initial = initial;
        actor->start = start;
        actor->duration = time;
        f32 height = func_0036F548(&D_00698E48, 2.0f, 13.0f);
        /* matching device: pack the two pairs in reverse issue order. */
        s128 xy = m2c_ee_ppacw_bits(height, 0.0f);
        s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
        actor->offset = m2c_ee_ppacw(zw, xy);
        self->turn = false;
    }
    f32 speed = !self->fast ? 100.0f : 25.0f;
    Vec v = setY(actor->velocity, actor->height);
    Vec dir = __builtin_mips5900_vmulf(15, v, actor->scale, v);
    func_003452F8(actor, dir, func_0057F64C, speed, 0.5f);
    actor->height1 = actor->height2 = actor->height = 6.0f;
    actor->dx = actor->dy = 0;
    void *sound = self->actor->sound;
    func_003482C0(sound, self->handle, 8, D_0070AAC0, 1.0f);
    func_00349B50(sound, D_0070A9F0);
    s32 (*handler)() = D_0070AB58.handler;
    s32 adjustment = D_0070AB58.adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    return func_00351218(self);
}
}
