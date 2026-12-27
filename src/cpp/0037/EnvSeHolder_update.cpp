// EnvSeHolder_update: calls EnvSe_update on every 0x70-byte element of the owner's list (iterator kept in memory: a class
// iterator with a default constructor, as retail's sw zero then reload).
#include "common.h"

struct Elem { u8 bytes[0x70]; };
struct Vec { Elem *first, *last; };
struct Owner { Vec *list; };

template <class T>
struct Iter {
    T *p;
    Iter() : p(0) {}
    T &operator*() const { return *p; }
    Iter &operator++() { ++p; return *this; }
    bool operator!=(T *e) const { return p != e; }
};

extern "C" void EnvSe_update(Elem *);
extern "C" void EnvSeHolder_update(Owner *self)
{
    Iter<Elem> it;
    for (it.p = self->list->first; it != self->list->last; ++it) {
        EnvSe_update(&*it);
    }
}
