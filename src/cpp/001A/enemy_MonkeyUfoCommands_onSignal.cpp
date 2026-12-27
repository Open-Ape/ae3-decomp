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
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
extern Name D_006D4B00, D_006D4B20;
extern char D_006D4B40[], D_006D4B48[];
void Zenmai_initialize(void *, void *, const char *, void *, s32);
void Zenmai_show(void *, s32);
void Zenmai_setDirection(void *, f32);
void enemy_MonkeyUfo_fireWeapon(void *, void *);
}

struct Item001AFB88 {
    u8 pad[0xD0];
};

/* Field names are inferred from command arguments and store offsets. */
struct Model001AFB88 {
    u8 pad[0x10];
    u8 receiver[0x24];
    void *model;
    u8 gap[0x700 - 0x38];
    void *target;
    u8 gap704[0x1C];
    Item001AFB88 items[];
};

struct Owner001AFB88 {
    void *vtable;
    Model001AFB88 *state;
};

/* Processes windup key initialization and rotation commands and requests the selected weapon on an Rbullet signal. */
extern "C" void enemy_MonkeyUfoCommands_onSignal(Owner001AFB88 *owner, s32, s32, const char **args)
{
    /* matching device: keep the owner in s3 across the command lookups. */
    register Owner001AFB88 *self asm("s3") = owner;
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected;
    expected = D_006D4B00;
    if (key == expected) {
        s32 index = atoi(args[1]);
        if (!strcmp(args[2], D_006D4B40)) {
            s32 value = atoi(args[4]);
            Zenmai_initialize(&self->state->items[index], self->state->model, args[3], (void *)value, 0);
        } else if (!strcmp(args[2], D_006D4B48)) {
            Zenmai_show(&self->state->items[index], 1);
            Zenmai_setDirection(&self->state->items[index], atoff(args[3]));
        }
        return;
    }
    expected = D_006D4B20;
    if (key == expected) {
        enemy_MonkeyUfo_fireWeapon(self->state->receiver, self->state->target);
    }
}
