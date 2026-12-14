// func_00347A7C: draws the segment from->to of the object in the colour func_003473E8 gives for its id.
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

struct Seg {
    u8 pad0[4];
    s32 id;
    u8 pad8[8];
    v4si from;
    v4si to;
};

extern "C" v4si func_003473E8(s32) throw();
extern "C" void func_00247A9C(DbgDraw *, v4si, v4si, v4si, v4si) throw();

extern "C" void func_00347A7C(Seg *seg)
{
    Scope scope;
    v4si color = func_003473E8(seg->id);
    v4si to = seg->to;
    v4si from = seg->from;
    func_00247A9C(&GetD_0072C6E0(), from, color, to, color);
}
