/* matching device: -mno-check-zero-division omits the trap after the frame division. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Compares both quadwords of a name. */
static inline s32 equal128(s128 a, s128 b)
{
    s128 eq = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 lanes = eq;
    s32 same;
    /* matching device: reduce the packed lane mask to one flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"(lanes));
    return same;
}

struct Name {
    s128 a, b;
    bool empty() const { return equal128(a, 0) && equal128(b, 0); }
};

namespace std { void __throw_out_of_range(const char *); }
extern const char D_007164C8[];

/* The extra list is measured through its iterators. The longer test stays at the head of the loop. */
struct NameIterator {
    const Name *current;
    explicit NameIterator(const Name *const &p) : current(p) {}
    const Name *const &base() const { return current; }
};
static inline s32 operator-(const NameIterator &a, const NameIterator &b) { return a.base() - b.base(); }

/* Field names are inferred from the launch loop and the name tests. */
struct Launcher {
    u8 pad0[0x260];
    Name early, middle, late;
    u8 pad2C0[0x360 - 0x2C0];
    s32 count;
    u8 pad364[0x380 - 0x364];
    Name effect;
    u8 pad3A0[0x698 - 0x3A0];
    void *allocator;
    Name *first, *last;

    const Name &extra(u32 i) const
    {
        if (i >= extraSize())
            std::__throw_out_of_range(D_007164C8);
        return first[i];
    }

    NameIterator extraBegin() const { return NameIterator(first); }
    NameIterator extraEnd() const { return NameIterator(last); }
    u32 extraSize() const { return u32(extraEnd() - extraBegin()); }
    bool silent() const { return equal128(effect.a, 0) && equal128(effect.b, 0); }
    const Name *shot(s32 i) const
    {
        s32 slot = i * 20 / count;
        if (slot < 5)
            return &early;
        if (slot < 11)
            return &middle;
        if (slot < 21)
            return &late;
        return &early;
    }
};

extern "C" {
extern const char D_00698E48[];
s32 func_0036F508(const char *, s32, s32);
void func_005C31B8(Launcher *, void *, Name, s32);

static inline void launchExtra(Launcher *self, void *target)
{
    for (u32 i = 0; i < self->extraSize(); ++i) {
        s32 effect = self->silent() ? 0 : func_0036F508(D_00698E48, 0, 3);
        func_005C31B8(self, target, self->extra(i), effect);
    }
}

void func_005C2A40(Launcher *self, void *target)
{
    for (s32 i = 0; i < self->count; ++i) {
        Name name = *self->shot(i);
        if (!name.empty())
            func_005C31B8(self, target, name, self->silent() ? 0 : func_0036F508(D_00698E48, 0, 3));
    }
    launchExtra(self, target);
}
}
