#include "game/entity/ReviveEntity.h"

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

static inline Iter begin(ReviveEntity *self) { return Iter((Elem *const &)self->begin); }
static inline Iter end(ReviveEntity *self) { return Iter((Elem *const &)self->end); }

extern "C" void ReviveEntityPoint_draw(s32);

extern "C" void ReviveEntity_draw(ReviveEntity *self)
{
    for (Iter it = begin(self); it != end(self); ++it)
        ReviveEntityPoint_draw(*it);
}
