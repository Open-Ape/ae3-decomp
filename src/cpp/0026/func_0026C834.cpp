#include "common.h"

typedef s32 Elem;

struct Iter {
    Elem *cur;
    Iter() {}
    explicit Iter(Elem *const &p) : cur(p) {}
    Elem &operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    Elem *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }
struct Vec {
    int *start, *finish;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};

extern "C" void func_0026C1E0(s32);

extern "C" void func_0026C834(u8 *self)
{
    Vec *v = (Vec *)(self + 0x0);
    for (Iter it = v->begin(); it != v->end(); ++it)
        func_0026C1E0(*it);
}
