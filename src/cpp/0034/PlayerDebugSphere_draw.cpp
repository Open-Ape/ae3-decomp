// PlayerDebugSphere_draw: draws the object at its position with its size in the colour playerDebug_getColor gives for its id.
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

struct Obj {
    u8 pad0[4];
    s32 id;
    u8 pad8[8];
    v4si pos;
    f32 size;
};

extern "C" v4si playerDebug_getColor(s32) throw();
extern "C" void DbgDraw_addSphere(DbgDraw *, v4si, v4si, s32, f32) throw();

extern "C" void PlayerDebugSphere_draw(Obj *obj)
{
    Scope scope;
    v4si color = playerDebug_getColor(obj->id);
    v4si pos = obj->pos;
    DbgDraw_addSphere(&GetD_0072C6E0(), pos, color, 0, obj->size);
}
