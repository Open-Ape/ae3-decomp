// func_00576954: advances the object's timer while it is in state 1 and not done (done once the owner's limit is
// reached), then, with the debug display on, draws a line from pos to the object's position.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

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

/* A scope object with an empty destructor: the last call stays a call and returns here. */
struct Scope {
    ~Scope() {}
};

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Owner {
    u8 pad[0x3AC];
    f32 limit;
};

struct Obj {
    Owner *owner;
    u8 pad4[0xC];
    s32 state;
    u8 pad14[0xC];
    v4si pos;
    u8 pad30;
    bool done;
    u8 pad32[6];
    f32 timer;
};

extern f32 D_00635488;
extern bool D_006354E0;
extern bool D_006354E7;
extern bool D_006354E8;
extern "C" void func_00247A9C(DbgDraw *, v4si, v4si, v4si, v4si) throw();

static inline bool DebugShown()
{
    return D_006354E7 && D_006354E8 && !D_006354E0;
}

extern "C" void func_00576954(Obj *obj, v4si from)
{
    Scope scope;
    if (obj->state == 1 && !obj->done) {
        if (obj->timer < 0.0f)
            obj->timer = 0.0f;
        obj->timer += D_00635488;
        obj->done = obj->timer >= obj->owner->limit;
    }
    if (DebugShown()) {
        v4si to = obj->pos;
        v4si color = Vec4(1.0f, 0.0f, 0.0f, 0.5f);
        func_00247A9C(&GetD_0072C6E0(), from, color, to, color);
    }
}
