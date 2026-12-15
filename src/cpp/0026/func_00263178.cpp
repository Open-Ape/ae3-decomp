#include "common.h"

struct Elem_00263178 { u8 b[0x30]; };
struct Iter_00263178 {
    Elem_00263178 *p;
    Iter_00263178(Elem_00263178 *q) : p(q) {}
    bool operator!=(const Iter_00263178 &q) const { return p != q.p; }
    Iter_00263178 &operator++() { p++; return *this; }
    Elem_00263178 &operator*() const { return *p; }
};
struct Obj_00263178 {
    u8 pad0[0x5C];
    Elem_00263178 *begin;
    Elem_00263178 *end;
    u8 pad64[0x70 - 0x64];
    u8 m70[0xA0 - 0x70];
    u8 mA0[1];
};

extern "C" void func_0025FE58(void *a, f32 t);
extern "C" void func_00260084(void *a, f32 t);

extern "C" void func_00263178(Obj_00263178 *o, f32 t) {
    func_0025FE58(o->m70, t);
    func_00260084(o->mA0, t);
    for (Iter_00263178 it(o->begin); it != Iter_00263178(o->end); ++it) {
        func_0025FE58(&*it, t);
    }
}
