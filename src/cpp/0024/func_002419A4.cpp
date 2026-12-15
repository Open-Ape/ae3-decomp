#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Obj {
    u8 pad[0x20];
    v4si pos;
};


/* The game's lane read (out-of-line copy func_0044BD5C), matching device: qfsrv lane helper. */
static inline f32 Lane(v4si v, s32 i)
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "0"(t));
    return f;
}

struct Ref {
    v4si *p;
    s32 n;
};
extern "C" void func_00247D3C(DbgDraw *, v4si, v4si, s32, f32) throw();

extern "C" void func_002419A4(Obj *obj, v4si color)
{
    DbgDraw &d = GetD_0072C6E0();
    v4si pos = obj->pos;
    f32 w = Lane(pos, 3);
    Ref r = {&obj->pos, 3};
    func_00247D3C(&d, pos, color, 0, w);
}
