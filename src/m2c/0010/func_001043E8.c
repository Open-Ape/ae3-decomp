#include "common.h"

typedef struct {
    u8 pad[0x58];
    s32 cur;
    s32 prev;
    u8 pad60[4];
    s32 a;
    u8 pad68[4];
    s32 b;
} Obj;

void func_00104434(Obj *, s32);

void func_001043E8(Obj *self, s32 v, u8 reset) {
    self->prev = self->cur;
    self->cur = v;
    if (reset)
        func_00104434(self, 0);
    self->a = 0;
    self->b = 0;
}
