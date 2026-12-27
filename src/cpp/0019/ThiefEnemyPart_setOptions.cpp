#include "common.h"
#include "name_compare.h"

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return sameName(lo, n.lo) && sameName(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 enemyPoints_acquireAreaTriangles(const char *, void *);
f32 atoff(const char *);
extern Name D_006D16D0, D_006D16F0, D_006D1710, D_006D1730;
struct Point { u8 pad[0x20]; s128 value; };
extern void *stagePlaceholders;
Point *PlaceholderTable_find(void *, Name *);
}

/* The argument conversions and stores suggest these state fields. */
struct State {
    u8 pad[0x3A0];
    s32 index;
    u8 data[0x720 - 0x3A4];
    s128 point;
    u8 gap[0x1C];
    u8 flag;
    u8 rest[0xF];
    f32 amount;
};
struct Owner { void *table; State *state; };

/* Applies a placement option for the ambush area, entry distance, appearance flag or target position. */
extern "C" void ThiefEnemyPart_setOptions(Owner *self, s32 count, const char **args)
{
    Name key, expected, other;
    Octaword_fromText(&key, args[0]);
    expected = D_006D16D0;
    if (key == expected) {
        State *state = self->state;
        state->index = enemyPoints_acquireAreaTriangles(args[1], state->data);
        return;
    }
    expected = D_006D16F0;
    if (key == expected) {
        State *state = self->state;
        state->amount = atoff(args[1]);
        return;
    }
    expected = D_006D1710;
    if (key == expected) {
        self->state->flag = 1;
        return;
    }
    expected = D_006D1730;
    if (key == expected) {
        Octaword_fromText(&other, args[1]);
        Point *p = PlaceholderTable_find(stagePlaceholders, &other);
        self->state->point = p->value;
    }
}
