/* Passes a flag to every entry of the list that has the given name (names and layout are inferred). */
#include "common.h"
#include "name_compare.h"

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
void EnvSe_setOn(Entry *, bool);
void EnvSeHolder_setOn(Owner *, Name, bool);
}

static inline bool same(const Name &a, const Name &b)
{
    return sameName(a.v[0], b.v[0]) && sameName(a.v[1], b.v[1]);
}

void EnvSeHolder_setOn(Owner *self, Name name, bool on)
{
    Iter i;
    for (i = Iter(self->entries->first); i != Iter(self->entries->last); ++i) {
        if (same(i->name, name))
            EnvSe_setOn(&*i, on);
    }
}
