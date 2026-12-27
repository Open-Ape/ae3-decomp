#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
};

struct Obj20B {
    u8 pad[0x10];
    Name name;
};

static inline bool Match(const Obj20B *o, const Name *n)
{
    return sameName(o->name.a, n->a) && sameName(o->name.b, n->b);
}

struct Iter20B {
    Obj20B **p;
    Iter20B(Obj20B **q) : p(q) {}
    Obj20B *operator*() const { return *p; }
    Iter20B &operator++() { p++; return *this; }
    bool operator!=(const Iter20B &o) const { return p != o.p; }
};

struct Vec20B {
    Obj20B **begin_;
    Obj20B **end_;
    Iter20B begin() { return Iter20B(begin_); }
    Iter20B end() { return Iter20B(end_); }
};

extern "C" {
extern Vec20B D_00647A78;
}

/* Index of the registered object with the given name, or -1. */
extern "C" s32 cameras_getIndex(const Name *name)
{
    s32 i = 0;
    for (Iter20B it = D_00647A78.begin(); it != D_00647A78.end(); ++it, ++i) {
        if (Match(*it, name)) {
            return i;
        }
    }
    return -1;
}
