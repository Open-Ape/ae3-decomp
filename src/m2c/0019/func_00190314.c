#include "common.h"

typedef struct {
    u8 pad[0x30];
    void *anim;
    u8 pad34[0x7B8 - 0x34];
    s32 state;
} Actor;

u8 func_00275ED4(void *, s32);
s32 func_0017C614(Actor *, s32);

void func_00190314(s32 a0, s32 a1, Actor *self) {
    if (self->state == 2 || func_00275ED4(self->anim, 0) != 0)
        func_0017C614(self, 10);
    else
        func_0017C614(self, 7);
}
