/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations and -fno-optimize-sibling-calls keeps the last
   call inside the frame. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalize(Vec v)
{
    Vec d = dot3(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return scale(v, inv);
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

struct Actor;
struct Model { u8 pad0[4]; void *animation; };
struct Action {
    virtual void v0();
    u8 pad4[0x20 - 4];
    Actor *actor;
    u8 pad24[0x40 - 0x24];
    Vec direction;
    s32 state;
    u8 pad54[0x70 - 0x54];
    f32 height;
    u8 pad74[0xD0 - 0x74];
    s128 offset;
    f32 fE0, fE4, fE8, fEC, fF0, fF4, fF8, fFC, f100, f104, f108, f10C;
    u8 pad110[0x128 - 0x110];
    f32 f128, f12C, f130, f134, f138, f13C;
    s32 updateA, updateB;
};
struct Vt { u8 pad[0x14]; void (*enter)(Action *); };
struct Actor {
    u8 pad0[0x2E4];
    Model *model;
    u8 effects[0x47C - 0x2E8];
    u8 active;
    u8 pad47D[0x48C - 0x47D];
    s32 flags;
};
struct Update { s32 a, b; };
extern "C" {
extern u8 gameRandom[];
extern const Update D_00712B80;
void PlayerBody_closeGadgetSelect(Actor *);
Vec getCameraDirection();
f32 Random_float(void *, f32, f32);
void PlayerBody_lean(Actor *, f32, f32, f32, f32);
void PlayerFace_setMood(void *, s32);
void ModelNode_setMaterial(void *, s32);
s32 PlayerState_updateAll(Action *);
}

/* Closes gadget selection, prepares the camera and player pose, and starts the approach for the current kind of catch. */
extern "C" s32 CatchAction_stepBeginApproach(Action *self)
{
    Actor *actor = self->actor;
    actor->flags = 0xD2F8;
    actor->active = 1;
    PlayerBody_closeGadgetSelect(actor);
    self->state = 0;
    self->direction = normalize(setY(getCameraDirection(), 0.0f));
    self->offset = 0;
    self->f104 = 128.0f;
    self->f10C = 128.0f;
    self->f108 = 128.0f;
    self->fEC = 0.0f;
    self->fF0 = self->fF4 = 0.0f;
    self->fE0 = self->fE4 = 0.0f;
    self->fF8 = self->fFC = 0.0f;
    self->f134 = 0.0f;
    self->f138 = self->f13C = 0.0f;
    self->f128 = self->f12C = 0.0f;
    self->height = Random_float(gameRandom, 1.1f, 1.2f);
    PlayerBody_lean(actor, 1.0471973f, 1.0f, 10.0f, 0.3f);
    PlayerFace_setMood(actor->effects, 8);
    ModelNode_setMaterial(actor->model->animation, 13);
    (*(Vt **)self)->enter(self);
    self->updateA = D_00712B80.a;
    self->updateB = D_00712B80.b;
    return PlayerState_updateAll(self);
}
