// func_00347B5C: draws the object between from and to (w set to 1) in the colour func_003473E8 gives for its id.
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

/* v with its w lane set to 1.0f (the game's ppacw/prot3w/pcpyld helper). */
static inline v4si SetW1(v4si v)
{
    v4si u;
    __asm__("ppacw %0,%1,%2" : "=r"(u) : "r"(1.0f), "r"(v));
    u = __builtin_mips5900_prot3w(u);
    return (v4si)__builtin_mips5900_pcpyld((v2di)u, (v2di)v);
}

struct Seg {
    u8 pad0[4];
    s32 id;
    u8 pad8[8];
    v4si from;
    v4si to;
    f32 size;
};

extern "C" v4si func_003473E8(s32) throw();
extern "C" void func_002480B8(DbgDraw *, v4si, v4si, v4si, f32) throw();

extern "C" void func_00347B5C(Seg *seg)
{
    Scope scope;
    v4si color = func_003473E8(seg->id);
    v4si to = SetW1(seg->to);
    v4si from = SetW1(seg->from);
    func_002480B8(&GetD_0072C6E0(), from, to, color, seg->size);
}
