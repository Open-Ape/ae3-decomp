#include "common.h"

typedef struct {
    s32 ready;
    u8 pad[0xC];
    s32 target;
    u8 pad14[4];
    _Bool busy;
} Obj;

void func_0018194C(Obj *, s32);

void func_00181A00(Obj *self, s32 target) {
    if (self->ready != 0 && self->target == 0) {
        self->target = target;
        self->busy = 1;
        func_0018194C(self, 1);
    }
}
