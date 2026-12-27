#include "common.h"

struct Elem_001EA2D0 {
    s32 v;
};

extern "C" void StringVector_free(Elem_001EA2D0 *, s32);
struct Alloc_001EA2D0 {
    char pad;
    Alloc_001EA2D0() {}
    Alloc_001EA2D0(const Alloc_001EA2D0 &) {}
    void deallocate(Elem_001EA2D0 *p, s32 n) { StringVector_free(p, n); }
};

struct Vec_001EA2D0 {
    Elem_001EA2D0 *start;
    Elem_001EA2D0 *finish;
    Elem_001EA2D0 *eos;
};

extern "C" Vec_001EA2D0 D_0073A0A8;
extern "C" void string_destruct(Elem_001EA2D0 *);

/* Makes the empty list of fortune text names at the start of the program, or destroys it at the end. */
extern "C" void textFiles_initStatics(s32 init, s32 prio)
{
    if (((prio ^ 0xFFFF) | (init ^ 1)) == 0) {
        D_0073A0A8.start = 0;
        D_0073A0A8.finish = 0;
        D_0073A0A8.eos = 0;
    }
    if (((prio ^ 0xFFFF) | init) == 0) {
        Elem_001EA2D0 *p = D_0073A0A8.start;
        Elem_001EA2D0 *e = D_0073A0A8.finish;
        for (; p != e; ++p) {
            string_destruct(p);
        }
        Alloc_001EA2D0().deallocate(D_0073A0A8.start, D_0073A0A8.eos - D_0073A0A8.start);
    }
}
