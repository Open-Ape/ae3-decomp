/* matching device: -fforce-addr orders the key stores of the last call. */
#include "common.h"

struct Name {
    u128 lo, hi;
    Name() {}
    Name(const char *text);
};

struct Entry {
    s32 offset, unk4;
};

/* The entry list owns its array. */
struct EntryList {
    Entry *entries;
    s32 count;
    EntryList(const Name &name);
    ~EntryList() { delete[] entries; }
};

/* Partial layout: one flag per collectible, indexed by the entry offset. */
struct State {
    u8 pad0[0xCC];
    u8 found[1];

    /* matching device: the integer sum puts the offset first in the address. */
    void clear(s32 offset) { ((State *)(offset + (s32)this))->found[0] = 0; }
};

/* Stage names, ended by a null pointer. */
struct StageNames {
    const char *text[7];
};

extern "C" {
extern State D_00649910;
extern const Name D_006E9170, D_006E9190, D_006E91B0, D_006E91D0, D_006E91F0, D_006E9210;
extern const StageNames D_006E9268;
void *func_002716BC() throw();
void func_003714F4(void *, const Name &, const Name &) throw();
void func_0035AB88(Name *, const char *) throw();
void func_0025CC5C(EntryList *, const Name *) throw();
}

inline Name::Name(const char *text) { func_0035AB88(this, text); }
inline EntryList::EntryList(const Name &name) { func_0025CC5C(this, &name); }

/* The local copies alternate between two stack slots from one call to the next. */
static inline void setName(void *table, const Name &name, const Name &text)
{
    Name key = name;
    Name value = text;
    func_003714F4(table, key, value);
}

/* Sets three names and clears the found flags of the listed stages. */
extern "C" void func_002371B4()
{
    State *state = &D_00649910;
    void *table = func_002716BC();

    setName(table, D_006E9170, D_006E9190);
    setName(table, D_006E91B0, D_006E91D0);
    setName(table, D_006E91F0, D_006E9210);

    StageNames names = D_006E9268;
    for (s32 n = 0; names.text[n]; n++) {
        /* matching device: an unused name takes the upper slot, so the key gets the lower one. */
        Name spare;
        EntryList list = EntryList(Name(names.text[n]));
        for (s32 i = 0; i < list.count; i++)
            state->clear(list.entries[i].offset);
    }
}
