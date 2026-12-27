#include "common.h"

struct Item { u8 pad[0x30]; u8 current, saved; };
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

/* Remembers for every model of the scene whether it is shown, so that this can be restored after a demo has hidden some. */
extern "C" void SceneModels_saveShown(Vec *v)
{
    for (Iter it = v->begin(); it != v->end(); ++it)
        (*it)->saved = (*it)->current;
}
