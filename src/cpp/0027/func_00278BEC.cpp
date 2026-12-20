#include "common.h"

template <typename T>
class ArrayIterator {
    T *cur;
public:
    explicit ArrayIterator(T *p) : cur(p) {}
    T &operator*() const { return *cur; }
    ArrayIterator &operator++() { ++cur; return *this; }
    T *base() const { return cur; }
};

template <typename T>
inline bool operator!=(const ArrayIterator<T> &a, const ArrayIterator<T> &b) { return a.base() != b.base(); }

/* The first range holds quadword keys. The second holds pointers to entries. */
struct ManagedEntry {
    u8 pad[0x70];
    s32 state, value;
};
struct Manager {
    u128 *first, *last, *limit;
    ManagedEntry **start, **finish;
    u8 pad14[0x14];
    bool clear;
    ArrayIterator<ManagedEntry *> begin() { return ArrayIterator<ManagedEntry *>(start); }
    ArrayIterator<ManagedEntry *> end() { return ArrayIterator<ManagedEntry *>(finish); }
};

extern "C" s32 func_002789CC(ManagedEntry *, u128);
extern "C" void func_00278914(ManagedEntry *, s32, s32);

extern "C" void func_00278BEC(Manager *self)
{
    ArrayIterator<ManagedEntry *> it(0);
    if (self->clear) {
        for (it = self->begin(); it != self->end(); ++it)
            (*it)->value = 0;
        return;
    }
    for (it = self->begin(); it != self->end(); ++it)
        if ((*it)->state != 2)
            (*it)->value = 0;
    for (u128 *key = self->first; key != self->last; ++key)
        for (it = self->begin(); it != self->end(); ++it)
            if (func_002789CC(*it, *key))
                func_00278914(*it, 2, 1);
}
