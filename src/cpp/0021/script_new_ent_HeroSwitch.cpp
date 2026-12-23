#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }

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
void *HeroSwitchEntity_create(void *);
extern char D_006E16C8[];
Key script_getName(void *, int, const char *, const char *);
extern char D_006E0AC0[];

void script_new_ent_HeroSwitch(void *state, const char *name)
{
    struct { Key first, second; Key third; } data;
    Key initial;
    initial.low = 0;
    initial.high = 0;
    data.first.low = 0;
    data.first.high = 0;
    data.second.low = 0;
    data.second.high = 0;
    data.third.low = 0;
    data.third.high = 0;
    Octaword_fromText(&initial, name);
    data.first = initial;
    /* matching device: reuse the same result slot for all three lookups. */
    new (&initial) Key(script_getName(state, 2, D_006E0AC0, 0));
    data.second = initial;
    script_getNameOr(&initial, state, 2, D_006E16C8, data.third);
    data.third = initial;
    HeroSwitchEntity_create(&data);
}
}
