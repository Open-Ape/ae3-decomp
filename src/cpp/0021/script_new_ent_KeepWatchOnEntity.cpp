#include "common.h"

struct Key {
    s128 low, high;

    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

extern "C" {
void script_getNameOr(Key *, void *, int, const char *, const Key &);
void Octaword_fromText(Key *, const char *);
void *KeepWatchOnEntity_create(void *);
extern char D_006E1648[];

void script_new_ent_KeepWatchOnEntity(void *state, const char *name)
{
    struct { Key first, second; } data;
    Key fallback, initial;
    fallback.low = 0;
    fallback.high = 0;
    data.first.low = 0;
    data.first.high = 0;
    initial.low = 0;
    initial.high = 0;
    data.second.low = 0;
    data.second.high = 0;
    Octaword_fromText(&initial, name);
    data.first = initial;
    fallback = data.second;
    script_getNameOr(&initial, state, 2, D_006E1648, fallback);
    data.second = initial;
    KeepWatchOnEntity_create(&data);
}
}
