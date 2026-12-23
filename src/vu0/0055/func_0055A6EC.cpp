// func_0055A6EC: while the timeline at 0x1C is between its first two keys and nothing was hit yet, looks for a hittable
// object within the attack radius around the attack joint; on the first one it starts the hit effect and marks the hit.
// Draws the sphere in debug mode, then lets the effect at 0x10 update.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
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
    Timeline timeline;
    u8 pad20[0x24];
    bool hit;
};

struct Mgr;
struct Fx {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Start(Mgr *, s32) throw();
};

struct Mgr {
    virtual void v0();
    virtual void v1();
    virtual Fx *Create(v4si id) throw();
};

extern const Name D_00704CB0;
extern bool D_006354E0;
extern bool D_006354E7;
extern "C" {
f32 func_00313B20(Timeline *) throw();
f32 func_00313B34(Timeline *, s32) throw();
Matrix_00277E6C func_00277E6C(void *, const Name &);
void func_0028552C(void *, s128, f32, void *, u8) throw();
s32 func_00221668(Target *) throw();
Mgr *func_00221644(void) throw();
void func_00247D3C(DbgDraw *, v4sf, v4si, s32, f32) throw();
}

static inline bool DebugShown()
{
    return D_006354E7 && !D_006354E0;
}

extern "C" void func_0055A6EC(Hitter *h)
{
    Timeline *tl = &h->timeline;
    if (tl->data) {
        Body *b = h->body;
        if (!h->hit && func_00313B34(tl, 0) < func_00313B20(tl) && func_00313B20(tl) < func_00313B34(tl, 1)) {
        Matrix_00277E6C m = func_00277E6C(b->model, h->attack->joint);
        Actor *self = b->actor;
        v4sf pos = m * vz;
        HitList hits;
        func_0028552C(&hits, (s128)pos, h->attack->radius, self, 4);
        for (s32 i = 0; i < hits.count; i++) {
            if (func_00221668(hits.data[i].target)) {
                Fx *fx = func_00221644()->Create(D_00704CB0.v[0]);
                fx->Start(func_00221644(), 0);
                h->hit = true;
                break;
            }
        }
        if (DebugShown())
            func_00247D3C(&GetD_0072C6E0(), pos, Vec4(1.0f, 0.0f, 0.0f, 0.5f), 0, h->attack->radius);
        }
    }
    if (h->effect)
        h->effect->Update();
}
