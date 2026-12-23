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
void script_getNameOr(Key *, void *, int, const char *, Key);
void Octaword_fromText(Key *, const char *);
void *GuideEntity_create(void *);
extern char D_006E0AC0[];

void script_new_ent_Guide(void *state, const char *name)
{
    struct { Key first, second; } data;
    Key initial;
    initial.low = 0;
    initial.high = 0;
    data.first.low = 0;
    data.first.high = 0;
    data.second.low = 0;
    data.second.high = 0;
    Octaword_fromText(&initial, name);
    data.first = initial;
    script_getNameOr(&initial, state, 2, D_006E0AC0, data.second);
    data.second = initial;
    GuideEntity_create(&data);
}
}
