/* Looks a name up among the two trigger names. Neither the result nor the first argument is used. */
#include "common.h"
#include "name_compare.h"

struct Name {
    u128 v[2];
};

extern "C" {
extern s8 D_007450E8; /* guard of the names */
extern Name D_007450F0[2];
extern const char D_00718250[], D_00718260[]; /* "onDamage", "onTouch" */
void Octaword_fromText(Name *, const char *);
void EvInterface_checkEventName(void *, Name);
}

static inline bool same(const Name &a, const Name &b)
{
    return sameName(a.v[0], b.v[0]) && sameName(a.v[1], b.v[1]);
}

void EvInterface_checkEventName(void *, Name name)
{
    if (!D_007450E8) {
        Octaword_fromText(&D_007450F0[0], D_00718250);
        Octaword_fromText(&D_007450F0[1], D_00718260);
        D_007450E8 = 1;
    }
    for (s32 i = 0; i < 2; i++) {
        if (same(name, D_007450F0[i]))
            break;
    }
}
