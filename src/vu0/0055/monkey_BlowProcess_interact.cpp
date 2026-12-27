// monkey_BlowProcess_interact: while the timeline at 0x70 is between its first two keys, hits every object within the attack radius
// around the joint named by the attack (and in debug mode draws that sphere); then lets the effect at 0x10 update.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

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
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

static inline v4sf operator*(const Matrix_00277E6C &m, v4sf p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, (v4sf)m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.r[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.r[3], p, 8, o);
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
    u8 pad80[0xC];
    f32 radius;
};

struct Effect {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Update() throw();
};

struct Timeline {
    void *data;
};

struct Hitter {
    u8 pad[4];
    Body *body;
    u8 pad8[8];
    Effect *effect;
    u8 pad14[4];
    Attack *attack;
    u8 pad1C[4];
    u8 info[0x50];
    Timeline timeline;
};

extern bool preference_hideAll;
extern bool preference_monkey_debug;
extern "C" {
f32 MonkeyMotion_getTime(Timeline *) throw();
f32 MonkeyMotion_getTriggerTime(Timeline *, s32) throw();
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
void FoundObjects_constructInSphere(void *, s128, f32, void *, u8) throw();
void DbgDraw_addSphere(DbgDraw *, v4sf, v4si, s32, f32) throw();
}

static inline bool DebugShown()
{
    return preference_monkey_debug && !preference_hideAll;
}

extern "C" void monkey_BlowProcess_interact(Hitter *h)
{
    Timeline *tl = &h->timeline;
    if (tl->data) {
        f32 now = MonkeyMotion_getTime(tl);
        if (MonkeyMotion_getTriggerTime(tl, 0) < now && now < MonkeyMotion_getTriggerTime(tl, 1)) {
            Body *b = h->body;
            Actor *self = b->actor;
            Matrix_00277E6C m = Puppet_markMatrixByName(b->model, h->attack->joint);
            v4sf pos = m * vz;
            HitList hits;
            FoundObjects_constructInSphere(&hits, (s128)pos, h->attack->radius, self, 4);
            for (s32 i = 0; i < hits.count; i++)
                hits.data[i].target->OnHit(self, hits.data[i].part, h->info);
            if (DebugShown())
                DbgDraw_addSphere(&GetD_0072C6E0(), pos, Vec4(1.0f, 0.0f, 0.0f, 0.5f), 0, h->attack->radius);
        }
    }
    if (h->effect)
        h->effect->Update();
}
