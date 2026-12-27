#include "common.h"
#include "name_compare.h"

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return sameName(lo, n.lo) && sameName(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 atoi(const char *);
extern Name D_006D3C90, D_006D3CB0, D_006D3CD0;
u128 quadword_fromText(const char *);
}

/* Field names are inferred from command arguments and store offsets. */
struct Model001A85C8 {
    u8 pad[0x8B0];
    s32 first, second;
    u8 gap[8];
    u128 value;
    Name name;
    u8 rest[0xAA0 - 0x8F0];
    Name start, end;
};

struct Owner001A85C8 {
    void *vtable;
    Model001A85C8 *state;
};

/* Reads floor or rider options and reuses the first monkey name if no second name is given. */
extern "C" void enemy_MonkeyRobotEnemyPart_setOptions(Owner001A85C8 *self, s32 count, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected, other;
    expected = D_006D3C90;
    if (key == expected) {
        self->state->value = quadword_fromText(args[1]);
        self->state->first = atoi(args[2]);
        self->state->second = atoi(args[3]);
        return;
    }
    expected = D_006D3CB0;
    if (key == expected) {
        Model001A85C8 *model = self->state;
        Octaword_fromText(&other, args[1]);
        model->name = other;
        return;
    }
    other = D_006D3CD0;
    if (key == other) {
        {
            Model001A85C8 *model = self->state;
            Octaword_fromText(&expected, args[1]);
            model->start = expected;
        }
        if (count >= 3) {
            Model001A85C8 *model = self->state;
            Octaword_fromText(&expected, args[2]);
            model->end = expected;
        } else {
            Model001A85C8 *model = self->state;
            Octaword_fromText(&expected, args[1]);
            model->end = expected;
        }
    }
}
