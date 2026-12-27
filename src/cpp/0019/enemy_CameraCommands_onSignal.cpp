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
extern Name D_006D2630, D_006D2650;
extern char D_006D2670[], D_006D2678[], D_006D2680[], D_006D2688[], D_006D2690[];
void Zenmai_initialize(void *, void *, const char *, void *, s32);
void Zenmai_show(void *, s32);
void Zenmai_setDirection(void *, f32);
void Pulse_start(void *);
void enemy_CameraLook_initialize(void *, void *, const char *);
void enemy_CameraLook_bindPitchNode(void *, const char *);
void enemy_CameraLook_bindYawNode(void *, const char *);
extern s8 D_0072CB00;
extern u8 enemy_Camera_LookTarget_vtable[];
extern void *D_0072CD20;
}

struct Item0019B41C {
    u8 pad[0xA0];
    u8 field[0x30];
};

/* Field names are inferred from command arguments and store offsets. */
struct Model0019B41C {
    u8 pad[0x2C];
    void *model;
    u8 gap[0x670 - 0x30];
    u8 receiver[4];
    void *selected;
    u8 gap678[0x740 - 0x678];
    bool enabled;
    u8 gap741[3];
    f32 step;
    f32 angle;
    u8 gap74C[0x760 - 0x74C];
    u8 data[0xA0];
    Item0019B41C items[];
};

struct Owner0019B41C {
    void *vtable;
    Model0019B41C *state;
};

/* Processes animation commands that initialize or rotate the winding key, bind camera marks and joints or toggle
 * target tracking. */
extern "C" void enemy_CameraCommands_onSignal(Owner0019B41C *self, s32, s32, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected;
    expected = D_006D2630;
    if (key == expected) {
        s32 index = atoi(args[1]);
        if (!strcmp(args[2], D_006D2670)) {
            s32 value = atoi(args[4]);
            Zenmai_initialize(&self->state->items[index], self->state->model, args[3], (void *)value, 0);
        } else if (!strcmp(args[2], D_006D2678)) {
            Zenmai_show(&self->state->items[index], 1);
            Zenmai_setDirection(&self->state->items[index], atoff(args[3]));
            Pulse_start(self->state->items[index].field);
        }
        return;
    }
    expected = D_006D2650;
    if (key == expected) {
        if (!strcmp(args[2], D_006D2670)) {
            enemy_CameraLook_initialize(self->state->receiver, self->state->model, args[3]);
            Model0019B41C *state = self->state;
            void *target = state->data;
            if (!D_0072CB00) {
                D_0072CD20 = enemy_Camera_LookTarget_vtable;
                D_0072CB00 = 1;
            }
            void *selected = target;
            if (!target)
                selected = &D_0072CD20;
            /* matching device: finish the selection before reloading the model for both angles. */
            asm("" : "+r"(selected) : : "memory");
            state->selected = selected;
            self->state->step = 0.62831855f;
            self->state->angle = 3.14159274f;
        } else if (!strcmp(args[2], D_006D2680)) {
            enemy_CameraLook_bindPitchNode(self->state->receiver, args[3]);
        } else if (!strcmp(args[2], D_006D2688)) {
            enemy_CameraLook_bindYawNode(self->state->receiver, args[3]);
        } else if (!strcmp(args[2], D_006D2690)) {
            Model0019B41C *state = self->state;
            state->enabled = atoi(args[3]) != 0;
        }
    }
}
