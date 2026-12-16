#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct Name { v4si a, b; };
struct Action {
    void *vtable;
    u8 pad[0x3C];
    bool flag;
    u8 tail[0xF];
};
struct Slot { void (**vt)(Slot *, s32); };
struct Actor {
    u8 pad[0x30];
    s128 pos;
    u8 pad40[0x18];
    Slot slot;
    u8 pad5C[0x368];
    u8 flag;
};
struct Self { u8 pad[0x14]; Actor *actor; };

extern "C" {
extern u8 D_006B4E68[];
extern const char D_00717FD0[], D_00717FF0[], D_00718008[], D_00718010[];
s32 func_005D6F78(Actor *);
void func_0037C0D8(const char *);
Name func_0037BDC8(const char *, const char *);
Name func_0035AB88(const char *);
void func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
void *_Znwj(u32);
void func_00378100(Action *, const Name &);
void func_003781D0(Self *, Action *);
}

extern "C" void func_005D6A80(Self *self)
{
    Actor *actor = self->actor;
    actor->slot.vt[0](&actor->slot, 0);
    Actor *target = self->actor;
    if (target->flag || func_005D6F78(target)) {
        func_0037C0D8(D_00717FD0);
        s128 pos = self->actor->pos;
        func_0036252C(func_0037BDC8(D_00717FF0, D_00718008), pos, 64, 64, 0, 0, 0, 1.0f);
        Action *action = (Action *)_Znwj(sizeof(Action));
        func_00378100(action, func_0035AB88(D_00718010));
        action->flag = false;
        action->vtable = D_006B4E68;
        func_003781D0(self, action);
    }
}
