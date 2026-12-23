#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layouts inferred from the vector loads, animation calls and state update. */
typedef float Vec __attribute__((vector_size(16)));
/* The copy is a block copy of the 32-byte text. */
struct Name {
    s128 key[2];
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(*this)); }
};
struct Clip { s128 data[3]; };
struct Handle { u16 id, generation; };
struct State { void *handler, *adjustment; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Figure { u8 pad[4]; void *state; };
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x284];
    Figure *figure;
    u8 controller[0xE8];
    u8 sound[0x90];
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    State next;
};

/* matching device: vf0 holds the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");
static inline Vec up()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}
static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert a height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}
}

extern "C" {
extern void *D_00697CF0;
extern const Name D_00709FF0;
extern const State D_0070A010;
extern const char D_0070A018[], D_0070A028[], D_0070A038[], D_0070A048[], D_0070A060[], D_0070A070[],
    D_0070A080[], D_0070A090[];
void func_00332428(void *, s32);
void func_0033A980(void *, s32);
s32 func_00350988(void);
s32 func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
const char *func_0034367C(Actor *, const char *, s32);
void ExploadeEntity_create(const Name *, const char *, s128, Vec, void *);
void func_0020C0F8(f32, f32, f32, f32);
void Octaword_fromText(Name *, const char *);
void *func_00165578(Handle *, const Name *, s128);
void func_001653D0(Handle *);
void func_00349B50(void *, const char *);
void func_00168838(f32, f32);
s32 func_00351218(Action *);

/* Starts the actor's own version of the named clip. */
static inline void play(Actor *actor, const char *name, s32 slot, f32 rate)
{
    Clip clip;
    /* matching device: the shared clip pointer sets the argument order of the lookup. */
    Clip *target = &clip;
    func_00350FA8(target, func_0034367C(actor, name, -1));
    func_0031AF8C(func_00344DA0(actor), target, slot, rate)->part->enabled = 1;
}

/* Lands the costume change: plays the pose for the current scene, the dust effect and three voice lines. */
s32 func_005826E4(Action *self)
{
    /* matching device: function scope keeps these two clips apart from the inlined one. */
    Clip first, second;
    Actor *actor = self->actor;
    func_00332428(actor->controller, 8);
    func_0033A980(actor->figure->state, -1);
    if (func_00350988() == 7) {
        func_00350FA8(&first, D_0070A028);
        func_00350FA8(&second, D_0070A038);
        Node *node = func_0031AF8C(func_00344DA0(actor), &first, 0, 1.0f);
        node->part->enabled = 1;
        func_0031AF8C(node, &second, 0, 1.0f)->part->enabled = 1;
    } else {
        play(actor, D_0070A018, 5, 1.0f);
        /* matching device: read the position first, then copy the name; this order fixes the loads. */
        Vec top = up();
        s128 point = actor->position;
        f32 height = actor->height;
        Name name(D_00709FF0);
        void *world = D_00697CF0;
        ExploadeEntity_create(&name, D_0070A090, setY(point, height), top, world);
    }
    func_0020C0F8(0.6f, 2.0f, 0.333333f, 0.0f);
    Name effect;
    Handle handle;
    Octaword_fromText(&effect, D_0070A048);
    func_00165578(&handle, &effect, setY(actor->position, actor->height));
    func_001653D0(&handle);
    func_00349B50(actor->sound, D_0070A060);
    func_00349B50(actor->sound, D_0070A070);
    func_00349B50(actor->sound, D_0070A080);
    func_00168838(0.3f, 0.3f);
    void *handler = D_0070A010.handler;
    void *adjustment = D_0070A010.adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    return func_00351218(self);
}
}
