#include "common.h"

/* matching device: -O2 -fno-guess-branch-probability preserves the loop exit. */
struct Iter {
    s32 *cur;
    explicit Iter(s32 *const &p) : cur(p) {}
    s32 *const &base() const { return cur; }
    s32 &operator*() const { return *cur; }
    Iter operator++(int) { Iter old = *this; ++cur; return old; }
};

inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }

struct Vec {
    s32 *start, *finish, *capacity;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};

extern "C" s32 *func_004ED320(Vec *, s32 *);

extern "C" void func_004ED2C4(u8 *self, s32 value)
{
    Vec *v = (Vec *)(self + 0x14);
    Iter last = v->end();
    for (Iter it = v->begin(); it != last; it++) {
        if (*it == value) {
            func_004ED320(v, it.cur);
            return;
        }
    }
    /* matching device: keep the end iterator live at loop exit. */
    __asm__("" : "+r"(last));
}
