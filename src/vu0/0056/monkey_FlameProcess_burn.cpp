// monkey_FlameProcess_burn: while the timer at 0xA8 is past 0.2, hits every object within a capsule along the direction at 0x20
// (from 4 to 18 times the owner scale past the base at 0x30), and in debug mode draws that capsule.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the word lanes on the EE. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the word lanes on the EE. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Target;
struct Actor;

struct Hit {
    Target *target;
    s32 part;
};

extern "C" void EntityHitList_destruct(struct HitList *) throw();

struct HitList {
    Hit *data;
    s32 count;
    s8 status;
    ~HitList() { EntityHitList_destruct(this); }
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 OnHit(Actor *, s32, void *) throw();
};

struct Owner {
    u8 pad[0xEC];
    f32 scale;
};

struct Body {
    u8 pad[4];
    Actor *actor;
};

struct Hitter {
    u8 pad[4];
    Body *body;
    u8 pad8[0x10];
    Owner *owner;
    u8 pad1C[4];
    v4sf dir;
    v4sf base;
    u8 pad40[0xA8 - 0x40];
    f32 timer;
};

extern "C" const f32 D_00706FE4;
extern bool preference_hideAll;
extern bool preference_monkey_debug;
extern "C" {
void FoundObjects_constructInCapsule(HitList *, v4sf from, v4sf to, f32 radius, Actor *self, s32 kind) throw();
/* matching device: full capsule arguments; the matched definition names only the context. */
void DbgDraw_addCylinderBetween(DbgDraw *, v4sf, v4sf, v4si, s32, f32) throw();
}

static inline v4sf Mul(v4sf v, f32 s)
{
    v = __builtin_mips5900_vmulf(15, v, s, v);
    return v;
}

static inline v4sf Add(v4sf a, v4sf b)
{
    v4sf r;
    r = __builtin_mips5900_vadd(15, a, b, a);
    return r;
}

static inline bool DebugShown()
{
    return preference_monkey_debug && !preference_hideAll;
}

extern "C" void monkey_FlameProcess_burn(Hitter *h)
{
    if (0.2f < h->timer) {
        f32 scale = h->owner->scale;
        /* matching device: write the product to a register other than the direction's. */
        v4sf dir = h->dir;
        v4sf far;
        asm("vmulx.xyzw %0,%1,%2x" : "=&j"(far) : "j"(dir), "j"(scale));
        /* matching device: load the mapped width after the product, and keep vf1 free for the scalar factors. */
        const f32 *addr;
        f32 three;
        asm("lui %0,%%hi(D_00706FE4)\n\taddiu %0,%0,%%lo(D_00706FE4)\n\tlwc1 %1,0(%0)"
            : "=&r"(addr), "=f"(three), "+j"(far) : "j"(dir) : "vf1");
        v4sf near;
        near = __builtin_mips5900_vmove(15, far, near);
        f32 width = scale * three;
        HitList hits;
        Body *body = h->body;
        Actor *self = body->actor;
        far = Mul(far, 18.0f);
        v4sf base = h->base;
        far = Add(base, far);
        near = Mul(near, 4.0f);
        /* matching device: keep the body pointer live until both factors are loaded. */
        asm("" : "+f"(width) : "r"(body), "j"(near));
        near = Add(base, near);
        v4sf from = near;
        v4sf to = far;
        FoundObjects_constructInCapsule(&hits, from, to, width, self, 4);
        for (s32 i = 0; i < hits.count; i++)
            hits.data[i].target->OnHit(self, hits.data[i].part, &h->dir);
        if (DebugShown())
            DbgDraw_addCylinderBetween(&GetD_0072C6E0(), from, to, Vec4(1.0f, 0.0f, 0.0f, 1.0f), 0, scale * 3.0f);
    }
}
