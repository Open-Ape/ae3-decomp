/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Target;
struct Hit {
    Target *target;
    s32 part;
};

extern "C" void func_0044BE94(struct HitList *) throw();

struct HitList {
    Hit *data;
    s32 count;
    bool active;
    ~HitList() { func_0044BE94(this); }
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void OnHit(void *, s32, s32, s128) throw();
};

struct Sphere {
    s128 center;
    f32 radius;
    Sphere() {}
};

struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x42C];
    u32 flags;
    u8 pad490[0xF0];
    s128 head;
    u8 pad590[0x2B0];
    s32 action;
};

extern "C" {
extern void *D_00697CF0;
s32 func_00350988() throw();
s32 func_00343800(Actor *) throw();
HitList func_0028552C(s128, void *, s32, f32) throw();
void func_00347580(s32, s128, s32, f32) throw();
}

static inline s128 WithY(s128 v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the lanes in integer registers. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

/* The call goes through a helper, which also settles the saved registers of the loop. */
static inline void Strike(Target *target, void *kind, s32 part, s128 at)
{
    target->OnHit(kind, 0, part, at);
}

/* Strikes everything near the head and, unless the actor is held, near the body. */
extern "C" void func_00350538(Actor *self)
{
    if ((self->flags & 1) == 0) {
        Sphere spheres[2];
        spheres[0].center = self->head;
        spheres[0].radius = 5.5f;
        if (self->action == 0x17 && func_00350988() == 7)
            *(Vec *)&spheres[0].center = Add(*(Vec *)&spheres[0].center, MakeVec4(0.0f, 3.0f, 0.0f, 0.0f));
        s32 held = func_00343800(self);
        s32 count = 1;
        if (!held) {
            spheres[1].center = WithY(self->position, self->height);
            spheres[1].radius = 1.5f;
            count = 2;
        }
        if (count != 0) {
            s32 left = count;
            Sphere *sphere = spheres;
            do {
                s128 center = sphere->center;
                f32 radius = sphere->radius;
                HitList hits = func_0028552C(center, 0, 1, radius);
                for (s32 i = 0; i < hits.count; ++i)
                    Strike(hits.data[i].target, D_00697CF0, hits.data[i].part, sphere->center);
                ++sphere;
                func_00347580(2, center, 0, radius);
            } while (--left != 0);
        }
    }
}
