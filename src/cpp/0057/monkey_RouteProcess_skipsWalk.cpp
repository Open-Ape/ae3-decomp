#include "common.h"
#include "name_compare.h"

/* Compares four words like equal; the zero test of the inverted mask stays a real comparison. */
static inline s64 equalFirst(u128 a, u128 b)
{
    u64 bits = equalWords(a, b);
    u64 n;
    /* matching device: keep the inversion separate so the comparison can pair with a stack store. */
    asm("nor %0,$0,%1" : "=r"(n) : "r"(bits));
    s64 result = 0;
    if (n == 0) {
        result = 1;
        n = 1; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

struct Key {
    u128 a, b;
    bool matchesFirst(const Key &k) const
    {
        return equalFirst(a, k.a) && sameName(b, k.b);
    }

    bool operator==(const Key &k) const
    {
        return sameName(a, k.a) && sameName(b, k.b);
    }
};

extern "C" {
extern Key D_00708730;
extern Key D_00708750;
extern Key D_00708770;
extern Key D_00708790;
extern Key D_007087B0;
extern Key D_007087D0;
}

struct State {
    u8 pad[0x40];
    const Key *key;
    s32 active;
    u8 gap[0x10];
    u32 flags;
};
struct Action { u8 pad[0x20]; State *state; };

static inline bool matches(State *state)
{
    Key key, ref0, ref1, ref2, ref3, ref4, ref5;
    key = *state->key;
    ref0 = D_00708730;
    return key.matchesFirst(ref0) ||
           key == (ref1 = D_00708750) ||
           key == (ref2 = D_00708770) ||
           key == (ref3 = D_00708790) ||
           key == (ref4 = D_007087B0) ||
           key == (ref5 = D_007087D0);
}

/* Whether the monkey need not walk to the point first, because the point says so or its action brings the monkey there
 * itself. */
extern "C" s32 monkey_RouteProcess_skipsWalk(Action *self)
{
    State *state = self->state;
    if (state->flags & 2)
        return 1;
    if (state->active && matches(state))
        return 1;
    return 0;
}
