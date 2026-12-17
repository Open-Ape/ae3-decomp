#include "common.h"

struct Elem { s32 v; };

struct Iter {
    Elem *cur;
    Iter() {}
    explicit Iter(Elem *const &p) : cur(p) {}
    Elem &operator*() const { return *cur; }
    Iter &operator++()
    {
        cur = cur + 1;
        return *this;
    }
    Elem *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }

struct Vec {
    Elem *start, *finish;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};

struct Name { u128 first, second; };
extern Name D_0063F990;
extern Vec D_0063F980;
extern "C" s32 func_001EE10C(s32, s32);

extern "C" s32 func_001EE8E0(s32 arg)
{
    Name empty;
    empty.second = empty.first = 0;
    D_0063F990 = empty;

    s32 result = 1;
    for (Iter it = D_0063F980.begin(); it != D_0063F980.end(); ++it) {
        if (!func_001EE10C((*it).v, arg))
            result = 0;
    }
    return result;
}
