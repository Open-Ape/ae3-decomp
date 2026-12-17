#include "common.h"

struct Item281 {
    virtual bool IsActive();
    virtual u128 Get();
};

struct Entry281 {
    Item281 *item;
    u8 pad[0x8C];
};

struct Iter281 {
    Entry281 *p;
    Iter281(Entry281 *q) : p(q) {}
    Entry281 &operator*() const { return *p; }
    Entry281 *operator->() const { return p; }
    Iter281 &operator++()
    {
        /* matching device: keep the incremented cursor in t7. */
        register Entry281 *next asm("t7") = p + 1;
        /* matching device: advance before testing the reloaded limit. */
        asm("" : "+r"(next));
        p = next;
        return *this;
    }
    bool operator!=(const Iter281 &o) const { return p != o.p; }
};

struct Vec281 {
    Entry281 *begin_;
    Entry281 *end_;
    Iter281 begin() { return Iter281(begin_); }
    Iter281 end() { return Iter281(end_); }
};

struct Obj281 {
    u8 pad[0x34];
    Vec281 *list;
};

extern "C" void func_00281180(Obj281 *self, u128 v);

/* Feeds the value of every active item to the owner. */
extern "C" void func_00281198(Obj281 *self)
{
    for (Iter281 it = self->list->begin(); it != self->list->end(); ++it) {
        if (it->item->IsActive()) {
            func_00281180(self, it->item->Get());
        }
    }
}
