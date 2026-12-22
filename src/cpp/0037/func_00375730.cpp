/* Passes a flag to every entry of the list that has the given name (names and layout are inferred). */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    /* matching device: reduce the lane masks to one flag, which has no C form. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    u128 v[2];
};

struct Entry {
    Name name;
    u8 pad20[0x50];
};

struct Entries {
    Entry *first, *last;
};

struct Owner {
    Entries *entries;
};

struct Iter {
    Entry *entry;
    Iter() { entry = 0; }
    Iter(Entry *e) : entry(e) {}
    Iter &operator++() { ++entry; return *this; }
    Entry &operator*() const { return *entry; }
    Entry *operator->() const { return entry; }
};

static inline bool operator!=(const Iter &a, const Iter &b) { return a.entry != b.entry; }

extern "C" {
void func_00375590(Entry *, bool);
void func_00375730(Owner *, Name, bool);
}

static inline bool same(const Name &a, const Name &b)
{
    return Eq(a.v[0], b.v[0]) && Eq(a.v[1], b.v[1]);
}

void func_00375730(Owner *self, Name name, bool on)
{
    Iter i;
    for (i = Iter(self->entries->first); i != Iter(self->entries->last); ++i) {
        if (same(i->name, name))
            func_00375590(&*i, on);
    }
}
