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
extern Name D_006D3360, D_006D3380;
extern char D_006D33A0[], D_006D33A8[], D_006D33B0[], D_006D33B8[];
void Zenmai_initialize(void *, void *, const char *, void *, s32);
void Zenmai_show(void *, s32);
void Zenmai_setDirection(void *, f32);
void Pulse_start(void *);
s32 enemy_ActionMachine_dispatch(void *, s32);
}

struct Item001A2CCC {
    u8 pad[0xA0];
    u8 field[0x30];
};

/* Field names are inferred from command arguments and store offsets. */
struct Model001A2CCC {
    u8 pad[0x20];
    void *model;
    u8 gap[0x638 - 0x24];
    u8 first[0x18], second[0x7C0 - 0x650];
    Item001A2CCC items[];
};

struct Owner001A2CCC {
    void *vtable;
    Model001A2CCC *state;
};

/* Handles winding key setup and rotation, requests a turn on Gun start and requests shooting completion on Gun stop. */
extern "C" void ShieldRobotCommands_onSignal(Owner001A2CCC *self, s32, s32, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected;
    expected = D_006D3360;
    if (key == expected) {
        s32 index = atoi(args[1]);
        if (!strcmp(args[2], D_006D33A0)) {
            s32 value = atoi(args[4]);
            Zenmai_initialize(&self->state->items[index], self->state->model, args[3], (void *)value, 0);
        } else if (!strcmp(args[2], D_006D33A8)) {
            Zenmai_show(&self->state->items[index], 1);
            Zenmai_setDirection(&self->state->items[index], atoff(args[3]));
            Pulse_start(self->state->items[index].field);
        }
        return;
    }
    expected = D_006D3380;
    if (key == expected) {
        if (!strcmp(args[1], D_006D33B0))
            enemy_ActionMachine_dispatch(self->state->second, 3);
        else if (!strcmp(args[1], D_006D33B8))
            enemy_ActionMachine_dispatch(self->state->first, 2);
    }
}
