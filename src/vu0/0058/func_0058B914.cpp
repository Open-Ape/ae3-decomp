#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));

/* Offsets inferred from the accesses below and from the neighbouring states of this actor. */
struct Actor {
    u8 pad[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x80];
    Vec direction;
    u8 padF0[0x3D0 - 0xF0];
    u8 sound[0x90];
};
struct State { void (*handler)(); s32 adjustment; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0xC];
    State next;
    u8 pad38[0x20];
    s32 power;
};
struct Hud { u8 pad[0x80]; bool shown; };
struct Clip { u128 data[3]; };
struct Name {
    /* matching device: the copy goes through a union member, which sets its place among the vector operations. */
    union { char text[32]; u128 data[2]; };
    Name(const Name &o) { data[0] = o.data[0]; data[1] = o.data[1]; }
};
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic; vf0 holds the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline u128 withY(u128 v, f32 y)
{
    u128 xy;
    /* matching device: interleave the height with the X of the position. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline u128 up()
{
    Vec v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return (u128)v;
}
}

extern "C" {
extern const Name D_0070B860;
extern const State D_0070B880;
extern const char D_0070B720[], D_0070B888[], D_0070B898[], D_0070B8A8[], D_0070B8B8[];
extern f32 D_00635488;
extern Hud *D_00697154;
extern void *D_00697CF0;
void func_00239324(const Name &, const char *, u128, u128, void *);
void func_00349B2C(void *, const char *);
void func_003497A8(void *, s32);
void func_00349EC8(void *, s32, f32);
void func_0020C0F8(f32, f32, f32, f32);
void func_00168968(f32, f32, f32);
s32 func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
s32 func_00350970();
s32 func_00351218(Action *);

/* The landing blast: its effect, sound, camera shake and clip all grow with the power level. */
void func_0058B914(Action *self)
{
    Actor *actor = self->actor;
    const char *effect = self->power < 2 ? D_0070B888 : self->power == 2 ? D_0070B8A8 : D_0070B898;
    Vec ahead = __builtin_mips5900_vmulf(15, actor->direction, 7.0f, actor->direction);
    ahead = __builtin_mips5900_vadd(15, (Vec)withY(actor->position, actor->height), ahead, ahead);
    u128 normal = up();
    void *world = D_00697CF0;
    func_00239324(Name(D_0070B860), effect, (u128)ahead, normal, world);

    void *sound = actor->sound;
    func_00349B2C(sound, D_0070B720);
#ifdef VERSION_SCPS_15096
    func_003497A8(sound, 46);
#else
    func_003497A8(sound, 47);
#endif
    func_00349EC8(sound, 11, self->power < 2 ? 0.7f : 1.0f);
    func_0020C0F8(self->power * 0.4f + 0.3f, self->power + 2.0f, D_00635488 * (self->power * 10 + 30), 0.0f);
#ifdef VERSION_SCPS_15096
    func_00168968(self->power * 0.6f, 0.0f, self->power * 5.0f);
#else
    func_00168968(self->power * 0.6f, 0.0f, self->power * 2.0f);
#endif

    Clip clip;
    func_00350FA8(&clip, D_0070B8B8);
    func_0031AF8C(func_00344DA0(actor), &clip, 0, 1.0f - (self->power - 1) * 0.25f)->part->enabled = 1;
    if (!func_00350970())
        D_00697154->shown = true;

    void (*handler)() = D_0070B880.handler;
    s32 adjustment = D_0070B880.adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    func_00351218(self);
}
}
