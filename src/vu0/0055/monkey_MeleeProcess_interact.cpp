#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 keeps the joint transform in VU0 registers. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: use the architectural VU0 constant. */
register v4sf vz asm("vf0");

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

/* matching device: preserve the local static and its guard. */
inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Matrix {
    v4sf r[4];
};

/* matching device: inline the matrix product before the debug draw call. */
static inline v4sf operator*(const Matrix &m, v4sf p)
{
    v4sf t = vz, o = vz;
    t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, o);
    return o;
}

struct Name {
    v4si v[2];
};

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
    bool active;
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

struct Model;
struct Body {
    u8 pad[4];
    Actor *actor;
    u8 pad8[0xC];
    Model *model;
};

struct Attack {
    u8 pad[0x60];
    Name joint;
    u8 pad80[4];
    f32 duration;
    u8 pad88[4];
    f32 radius;
};

struct Owner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Notify() throw();
};

struct Hitter {
    u8 pad[4];
    Body *body;
    u8 pad8[8];
    Owner *owner;
    u8 pad14[4];
    Attack *attack;
    u8 pad1C[4];
    u8 info[0x10];
    v4sf pos;
    u8 pad40[0x40];
    f32 timer;
    f32 limit;
};

extern bool preference_hideAll;
extern bool preference_monkey_debug;
extern "C" {
Matrix Puppet_markMatrixByName(Model *, const Name &) throw();
HitList FoundObjects_constructInSphere(v4sf pos, f32 radius, Actor *self, s32 kind) throw();
void DbgDraw_addSphere(DbgDraw *, v4sf, v4si, s32, f32) throw();
}

/* matching device: inline the debug guard at the call site. */
static inline bool DebugShown()
{
    return preference_monkey_debug && !preference_hideAll;
}

/* matching device: use the EE min.s instruction. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* The joint, radius and timer offsets follow the hit test and debug sphere calls. */
extern "C" void monkey_MeleeProcess_interact(Hitter *h)
{
    if (0.0f < h->timer && h->timer < h->limit) {
        Body *body = h->body;
        Actor *self = body->actor;
        bool any = false;
        Matrix m = Puppet_markMatrixByName(body->model, h->attack->joint);
        v4sf pos = m * vz;
        f32 radius = h->attack->radius;
        h->pos = pos;
        HitList hits = FoundObjects_constructInSphere(pos, radius, self, 4);
        for (s32 i = 0; i < hits.count; ++i)
            any |= hits.data[i].target->OnHit(self, hits.data[i].part, h->info) != 0;
        if (any)
            h->limit = Min(h->timer + 0.3f, h->limit);
        if (DebugShown()) {
            DbgDraw *ctx = &GetD_0072C6E0();
            f32 zero = 0.0f;
            /* matching device: pack the two color pairs and keep the second in a2. */
            register v4si zw asm("a2");
            v4si xy;
            asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(1.0f));
            asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.5f), "r"(zero));
            /* matching device: clear a3 before the final pack in the call delay slot. */
            register int mode asm("a3");
            asm("move %0,$0" : "=r"(mode), "+r"(zw));
            DbgDraw_addSphere(ctx, h->pos, __builtin_mips5900_ppacw(zw, xy), mode, h->attack->radius);
        }
    }
    if (h->owner)
        h->owner->Notify();
}
