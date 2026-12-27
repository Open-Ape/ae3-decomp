// memory_passTime: advances the object's timer while it is in state 1 and not done (done once the owner's limit is
// reached), then, with the debug display on, draws a line from pos to the object's position.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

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

extern f32 game_pictureTime;
extern bool preference_hideAll;
extern bool preference_monkey_debug;
extern bool preference_detailed_monkey;
extern "C" void DbgDraw_addLine(DbgDraw *, v4si, v4si, v4si, v4si) throw();

static inline bool DebugShown()
{
    return preference_monkey_debug && preference_detailed_monkey && !preference_hideAll;
}

extern "C" void memory_passTime(Obj *obj, v4si from)
{
    Scope scope;
    if (obj->state == 1 && !obj->done) {
        if (obj->timer < 0.0f)
            obj->timer = 0.0f;
        obj->timer += game_pictureTime;
        obj->done = obj->timer >= obj->owner->limit;
    }
    if (DebugShown()) {
        v4si to = obj->pos;
        v4si color = Vec4(1.0f, 0.0f, 0.0f, 0.5f);
        DbgDraw_addLine(&GetD_0072C6E0(), from, color, to, color);
    }
}
