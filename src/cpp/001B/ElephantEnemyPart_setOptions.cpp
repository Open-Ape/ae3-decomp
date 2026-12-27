#include "common.h"
#include "name_compare.h"

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return sameName(lo, n.lo) && sameName(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
extern Name D_006D56F0, D_006D5710, D_006D5730;
extern char D_006D5560[];
void *generatorProfile_find(const Name *);
s32 ExdbElephantProfile_getTypeName();
s32 configPool_findTable(void *, s32);
s32 ExdbElephantProfile_findRow(u8 **, const Name &);
void Elephant_MonkeyRider_initialize(void *, s32, const Name &, const Name &, const s128 &, const s128 &, const s128 &);
}

struct Pose001B46FC {
    u8 pad[0x40];
    s128 a, b;
    u8 gap[0x20];
    s128 c;
};

/* Field names are inferred from command arguments and store offsets. */
struct Model001B46FC {
    u8 pad[0x14];
    s32 handle;
    u8 gap[0x2C - 0x18];
    s32 second;
    u8 gap2[4];
    void *first;
    Pose001B46FC *pose;
    u8 gap3[0x6EC - 0x3C];
    u8 enabled;
    s32 count;
    u8 rest[0xF10 - 0x6F4];
    u8 left[0x60], right[0x60];
};

struct Owner001B46FC {
    void *vtable;
    Model001B46FC *state;
};

/* Reads the generator and elephant profiles from stage options and sets up two riders for the MONKEY option if the
 * elephant is enabled. */
extern "C" void ElephantEnemyPart_setOptions(Owner001B46FC *self, s32, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected, other;
    expected = D_006D56F0;
    if (key == expected) {
        Model001B46FC *model = self->state;
        Octaword_fromText(&other, args[1]);
        model->first = generatorProfile_find(&other);
        return;
    }
    other = D_006D5710;
    if (key == other) {
        s32 table = configPool_findTable(D_006D5560, ExdbElephantProfile_getTypeName());
        Model001B46FC *model = self->state;
        Octaword_fromText(&expected, args[1]);
        model->second = ExdbElephantProfile_findRow((u8 **)table, expected);
        return;
    }
    other = D_006D5730;
    if (key == other && self->state->enabled) {
        Name local;
        Pose001B46FC *pose = self->state->pose;
        s128 left[3] = { pose->c, pose->b, pose->a };
        Octaword_fromText(&local, args[1]);
        Octaword_fromText(&expected, args[1]);
        Elephant_MonkeyRider_initialize(self->state->left, self->state->handle, local, expected, left[2], left[1], left[0]);
        pose = self->state->pose;
        s128 right[3] = { pose->c, pose->b, pose->a };
        Octaword_fromText(&local, args[2]);
        Octaword_fromText(&expected, args[2]);
        Elephant_MonkeyRider_initialize(self->state->right, self->state->handle, local, expected, right[2], right[1], right[0]);
        self->state->count += 2;
    }
}
