// A step of the dynamite actor, place 12 of its function table boss_Manager_006A49C0_vtable: sets state 0 of its
// model and starts the blue effect.
#ifdef VERSION_SCPS_15096
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 in build.flags, as for the other functions of this actor. */
typedef int v4si __attribute__((vector_size(16)));

/* A 32-byte effect name. */
struct Name;
extern "C" void Octaword_fromText(Name *, const char *);
struct Name {
    s128 key[2];
    Name(const char *text) { Octaword_fromText(this, text); }
};

struct Actor {
    u8 pad00[0x5C];
    void *model;
};

extern "C" {
void func_001043E8(void *model, s32 state, u8 reset);
s128 func_00108830();
void ExploadeEntity_create(const Name &, const char *, s128 position, s128 direction, Actor *owner);
}

static inline v4si Pair(f32 x, f32 y)
{
    v4si v;
    /* matching device: the pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    return v;
}

static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy = Pair(x, y);
    return (s128)__builtin_mips5900_ppacw(Pair(z, w), xy);
}

extern "C" void func_JP_00463F8C(Actor *self)
{
    func_001043E8(self->model, 0, 1);
    ExploadeEntity_create(Name("Dinamite"), "blue_dinamite", func_00108830(), Vec4(0.0f, 1.0f, 0.0f, 0.0f), self);
}
#endif
