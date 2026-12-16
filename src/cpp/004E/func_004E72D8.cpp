#include "common.h"

struct Data { u8 pad[8]; f32 limit; };
struct Group {
    Data *data;
    s32 a, b, c, d, e, f;
    Group() { data = 0; b = 0; a = 0; c = 0; d = 0; e = 0; }
};
struct Timers {
    Group *groups[4];
    f32 limits[4], values[4];
    s32 state;
    u8 pad[12];
    s32 count;
};

extern "C" {
extern void *D_006A3320;
extern char D_006E4058[];
s32 func_0038E4BC(Group *, const char *);
void func_0038F6A8(Group *, s32, f32, f32, f32, f32);
void func_004E74B0(Timers *);
extern const char *D_006AE338[];
extern char D_006E43A8[], D_006E43C8[];
s32 func_0038FCC4(void *, const char *, const char *, const char *);
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038E0F4(Group *, s32);
void func_0038D280(Group *);
}

extern "C" void func_004E72D8(Timers *self)
{
    self->count = 0;
    for (s32 i = 0; i < 4; ++i) {
        u32 off = i * 4;
        Group **slot = (Group **)(off + (u32)self);
        Group *g = new Group;
        *slot = g;
        if (!D_006A3320)
            D_006A3320 = ::operator new(1);
        func_0038D2DC(g, func_0038FCC4(D_006A3320, D_006AE338[i], D_006E43A8, D_006E43C8));
        func_0038D610(g, 15);
        func_0038DA5C(*slot, 12);
        func_0038E0F4(*slot, 5);
        func_0038D280(*slot);
        self->limits[i] = (*slot)->data->limit - 1.0f;
        self->values[i] = 0.0f;
        func_0038D280(*slot);
    }
    func_0038F6A8(self->groups[3], func_0038E4BC(self->groups[3], D_006E4058), 0.0f, 1.0f, 0.0f, 0.0f);
    self->state = 6;
    func_004E74B0(self);
}
