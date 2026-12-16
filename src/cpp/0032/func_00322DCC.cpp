#include "common.h"

struct Elem_00322DCC {
    u8 data[0x100];
};

extern "C" void func_005802B4(Elem_00322DCC *, s32);
struct Alloc_00322DCC {
    char pad;
    Alloc_00322DCC() {}
    Alloc_00322DCC(const Alloc_00322DCC &) {}
    void deallocate(Elem_00322DCC *p, s32 n) { func_005802B4(p, n); }
};

struct Vec_00322DCC {
    Elem_00322DCC *start;
    Elem_00322DCC *finish;
    Elem_00322DCC *eos;
};

extern "C" Vec_00322DCC D_00697060;

extern "C" void func_00322DCC(s32 init, s32 prio)
{
    if (((prio ^ 0xFFFF) | (init ^ 1)) == 0) {
        D_00697060.start = 0;
        D_00697060.finish = 0;
        D_00697060.eos = 0;
    }
    if (((prio ^ 0xFFFF) | init) == 0) {
        Vec_00322DCC *v = &D_00697060;
        Elem_00322DCC *p = v->start;
        Elem_00322DCC *e = v->finish;
        /* The element destructor is empty. */
        for (; p != e; ++p) {
        }
        /* matching device: preserve the vector address across destruction. */
        __asm__("" : "+r"(v));
        Alloc_00322DCC().deallocate(v->start, v->eos - v->start);
    }
}
