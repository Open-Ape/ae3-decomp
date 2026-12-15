#include "common.h"

extern "C" void func_0049F498(s32 *p);
extern "C" void func_0049F5E0(s32 *p, s32 n);

struct Alloc {
    char pad;
    Alloc() {}
    Alloc(const Alloc &) {}
    void deallocate(s32 *p, s32 n) { func_0049F5E0(p, n); }
};

struct Vector {
    s32 *start;
    s32 *finish;
    s32 *end;
    void Free();
};

extern "C" Vector D_0063D710;

static inline void Destroy(s32 *first, s32 *last)
{
    for (; first != last; ++first)
        func_0049F498(first);
}

inline void Vector::Free()
{
    Destroy(start, finish);
    Alloc().deallocate(start, end - start);
}

extern "C" void func_0016800C(s32 init, s32 priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_0063D710.start = 0;
        D_0063D710.finish = 0;
        D_0063D710.end = 0;
    }
    if (((priority ^ 65535) | init) == 0) {
        Vector *v = &D_0063D710;
        Destroy(v->start, v->finish);
        Alloc().deallocate(v->start, v->end - v->start);
    }
}
