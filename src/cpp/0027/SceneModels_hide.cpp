#include "common.h"

struct Item { u8 pad[0x2C]; s32 flags; u8 current; };
typedef Item *Elem;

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
    Elem *start, *finish;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};

/* Hides all models of the scene that belong to one of the groups in the bit mask. */
extern "C" void SceneModels_hide(Vec *v, s32 mask)
{
    for (Iter it = v->begin(); it != v->end(); ++it)
        if ((*it)->flags & mask)
            (*it)->current = 0;
}
