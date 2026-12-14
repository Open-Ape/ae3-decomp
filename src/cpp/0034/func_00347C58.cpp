// func_00347C58: draws the object at its position with its size in the colour func_003473E8 gives for its id.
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

struct Obj {
    u8 pad0[4];
    s32 id;
    u8 pad8[8];
    v4si pos;
    f32 size;
};

extern "C" v4si func_003473E8(s32) throw();
extern "C" void func_00247D3C(DbgDraw *, v4si, v4si, s32, f32) throw();

extern "C" void func_00347C58(Obj *obj)
{
    Scope scope;
    v4si color = func_003473E8(obj->id);
    v4si pos = obj->pos;
    func_00247D3C(&GetD_0072C6E0(), pos, color, 0, obj->size);
}
