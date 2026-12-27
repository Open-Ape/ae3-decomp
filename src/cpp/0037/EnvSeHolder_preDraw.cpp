// EnvSeHolder_preDraw: calls EnvSe_preDraw on every 0x70-byte element of the owner's list (iterator kept in memory: a class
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

extern "C" void EnvSe_preDraw(Elem *);
extern "C" void EnvSeHolder_preDraw(Owner *self)
{
    Iter<Elem> it;
    for (it.p = self->list->first; it != self->list->last; ++it) {
        EnvSe_preDraw(&*it);
    }
}
