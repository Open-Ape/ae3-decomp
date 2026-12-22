/* matching device: -fforce-addr recomputes the address of the limits and values after the group calls. */
#include "common.h"

/* Layouts inferred from the 0x1C allocation, the frame limit and the paired timer values. */
struct Data { u8 pad[8]; f32 limit; };
struct Group {
    Data *data;
    s32 a, b, c, d, e, f;
    /* matching device: initialize all six fields before storing the group pointer. */
    Group() { data = 0; b = 0; a = 0; c = 0; d = 0; e = 0; }
};
struct Timers {
    Group *groups[5];
    f32 limits[5], values[5];
    bool forward, reverse;
    f32 step;
};

extern "C" {
extern void *D_006A3320;
extern const char *D_006AE358[];
extern char D_006E43A8[], D_006E43C8[];
s32 func_0038FCC4(void *, const char *, const char *, const char *);
/* matching device: the definition takes the second argument as a layout pointer. Same registers. */
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038E0F4(Group *, s32);
void func_0038E364(Group *, s32);
void func_0038D280(Group *);
}

/* Create five animation groups, take each group's last frame as its limit and clear the timers. */
extern "C" void func_004E76CC(Timers *self)
{
    for (s32 i = 0; i < 5; ++i) {
        Group *g = self->groups[i] = new Group;
        if (!D_006A3320)
            D_006A3320 = ::operator new(1);
        func_0038D2DC(g, func_0038FCC4(D_006A3320, D_006AE358[i], D_006E43A8, D_006E43C8));
        func_0038D610(g, 15);
        func_0038DA5C(self->groups[i], 12);
        func_0038E0F4(self->groups[i], 5);
        func_0038D280(self->groups[i]);
        self->limits[i] = self->groups[i]->data->limit - 1.0f;
        self->values[i] = 0.0f;
    }
    func_0038E364(self->groups[4], 4);
    for (s32 i = 0; i < 5; ++i)
        self->values[i] = 0.0f;
    self->forward = true;
    self->reverse = false;
    self->step = 0.001f;
}
