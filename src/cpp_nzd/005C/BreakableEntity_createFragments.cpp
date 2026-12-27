/* matching device: -mno-check-zero-division omits the trap after the frame division. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 a, b;
    bool empty() const { return emptyName(a) && emptyName(b); }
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
    bool silent() const { return emptyName(effect.a) && emptyName(effect.b); }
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
extern const char gameRandom[];
s32 Random_int(const char *, s32, s32);
void BreakableEntity_createFragment(Launcher *, void *, Name, s32);

static inline void launchExtra(Launcher *self, void *target)
{
    for (u32 i = 0; i < self->extraSize(); ++i) {
        s32 effect = self->silent() ? 0 : Random_int(gameRandom, 0, 3);
        BreakableEntity_createFragment(self, target, self->extra(i), effect);
    }
}

/* Makes all fragments of a broken object: the wanted number from its three models, then one for each extra model that
 * a message has added. */
void BreakableEntity_createFragments(Launcher *self, void *target)
{
    for (s32 i = 0; i < self->count; ++i) {
        Name name = *self->shot(i);
        if (!name.empty())
            BreakableEntity_createFragment(self, target, name, self->silent() ? 0 : Random_int(gameRandom, 0, 3));
    }
    launchExtra(self, target);
}
}
