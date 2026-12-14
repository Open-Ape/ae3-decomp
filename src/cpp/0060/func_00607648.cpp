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
    u8 pad[0xA4];
    int *start, *finish;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};

extern "C" void func_00607874(s32);

extern "C" void func_00607648(u8 *self)
{
    Vec *v = (Vec *)self;
    for (Iter it = v->begin(); it != v->end(); ++it)
        func_00607874(*it);
}
