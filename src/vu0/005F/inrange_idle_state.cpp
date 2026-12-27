// VInrangeButNotAcute_onUpdate: idle state of an enemy. Without a target it restarts the idle state; with one it
// switches to the "in range" state once the camera looks along the line between the two points by more than the
// tuned value.
/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

register Vec vz asm("vf0");

/* Layouts inferred from the calls and field accesses, as in VInrangeEffective_onUpdate. Field names are guesses. */
struct Name { s128 a, b; };
struct Pose {
    u8 pad[0x30];
    s128 position, rotation;
};
struct Owner {
    u8 pad0[0xF70];
    bool fF70;
    u8 padF71[0x10F0 - 0xF71];
    s128 f10F0;
};
struct State { const void *vt; u8 pad4[0x3C]; s32 f40; u8 pad44[0xC]; };
struct TimedState { const void *vt; u8 pad4[0x3C]; f32 time; u8 pad44[0x1C]; };
struct VInrangeButNotAcute {
    u8 pad0[0x14];
    Owner *owner;
};

extern "C" {
Pose *playerCamera_find();
Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const Name &);
void EntityState_changeTo(VInrangeButNotAcute *, void *);
s128 getPlayerPosition();
f32 luaParam_getNumber(const char *, f32);
void luaParam_setNamespaceFromEntity(Owner *);
void RangeCameraEntity_computeView(Owner *, s128 *from, s128 *to);
extern const u8 RangeCamera_VIdleState_vtable[], VInrangeEffective_vtable[];
extern const char D_0071AE80[], D_0071AF70[], D_0071AF80[];
}

/* Replaces w with one while preserving the other three lanes. */
static inline s128 point(const s128 &v)
{
    s128 c = v;
    Words t;
    /* matching device: pack the scalar without conversion. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(1.0f), "r"(c));
    t = __builtin_mips5900_prot3w(t);
    t = (Words)__builtin_mips5900_pcpyld((Pair)t, (Pair)c);
    return (s128)t;
}

static inline Vec difference(const s128 &a, const s128 &b)
{
    return __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a);
}

/* The squared length and the result share one variable, which decides the VU0 register numbers. */
static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    s128 bits = (s128)d;
    f32 f;
    /* matching device: extract the low word before the FPU transfer. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(bits));
    return f;
}

extern "C" void VInrangeButNotAcute_onUpdate(VInrangeButNotAcute *self)
{
    self->owner->f10F0 = getPlayerPosition();
    if (!self->owner->fF70) {
        State *next = (State *)operator new(sizeof(State));
        EntityState_construct_base(next, Octaword_fromText(D_0071AE80));
        next->f40 = 0;
        next->vt = RangeCamera_VIdleState_vtable;
        EntityState_changeTo(self, next);
        return;
    }
    s128 from, to;
    RangeCameraEntity_computeView(self->owner, &from, &to);
    Vec direction = normalized(difference(to, from));
    s128 target = point(playerCamera_find()->rotation);
    s128 eye = point(playerCamera_find()->position);
    Vec view = normalized(difference(target, eye));
    luaParam_setNamespaceFromEntity(self->owner);
    if (luaParam_getNumber(D_0071AF70, 0.0f) < dot(direction, view)) {
        TimedState *next = (TimedState *)operator new(sizeof(TimedState));
        EntityState_construct_base(next, Octaword_fromText(D_0071AF80));
        next->time = 0.0f;
        next->vt = VInrangeEffective_vtable;
        EntityState_changeTo(self, next);
    }
}
